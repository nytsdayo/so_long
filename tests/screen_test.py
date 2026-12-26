#!/usr/bin/env python3
"""so_long の実画面テスト。

Xephyr で独立した画面を開き、本物の minilibX で so_long を起動して、
キー入力を送り、描画されたピクセル・標準出力・終了コードを確かめる。

使い方: make && python3 tests/screen_test.py [--shots DIR]
必要なもの: Xephyr, python-xlib, Pillow, 起動中の X セッション
"""
import argparse
import os
import re
import subprocess
import sys
import tempfile
import time
from collections import deque

from PIL import Image, ImageChops
from Xlib import X, XK, display, protocol
from Xlib.ext import xtest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TILE = 128
TIMEOUT = 10
SCREEN = "2700x900"
ASSETS = {
    "1": "wall/wall.xpm",
    "0": "floor/floor.xpm",
    "P": "players/player.xpm",
    "E": "goal/goal.xpm",
    "C": "collect/collect.xpm",
}
MOVES = {"w": (0, -1), "a": (-1, 0), "s": (0, 1), "d": (1, 0)}


class Failure(Exception):
    pass


def check(condition, message):
    if not condition:
        raise Failure(message)


def wait_for(probe, message):
    limit = time.monotonic() + TIMEOUT
    while time.monotonic() < limit:
        value = probe()
        if value:
            return value
        time.sleep(0.01)
    raise Failure(f"{TIMEOUT}秒待っても変化なし: {message}")


def load_xpm(path):
    """XPM を (RGB画像, 比較する部分のマスク, 色が未定義の画素数) にする。

    透明 (None) と未定義の画素は minilibX の実装次第なので比較しない。
    """
    with open(path) as f:
        rows = re.findall(r'"([^"]*)"', f.read())
    width, height, colors, cpp = map(int, rows[0].split()[:4])
    table = {}
    for row in rows[1:1 + colors]:
        value = row[cpp:].split()[-1]
        table[row[:cpp]] = (None if value.lower() == "none" else
                            tuple(bytes.fromhex(value[1:])))
    image = Image.new("RGB", (width, height))
    mask = Image.new("L", (width, height))
    undefined = 0
    for y, row in enumerate(rows[1 + colors:1 + colors + height]):
        for x in range(width):
            key = row[x * cpp:(x + 1) * cpp]
            color = table.get(key)
            undefined += key not in table
            if color is not None:
                image.putpixel((x, y), color)
                mask.putpixel((x, y), 255)
    return image, mask, undefined


def solve(rows):
    """C を全部取って E に着く最短のキー列を返す。"""
    cells = {(x, y): c for y, r in enumerate(rows) for x, c in enumerate(r)}
    start = next(p for p, c in cells.items() if c == "P")
    coins = frozenset(p for p, c in cells.items() if c == "C")
    queue = deque([(start, coins, "")])
    seen = {(start, coins)}
    while queue:
        pos, left, keys = queue.popleft()
        if cells[pos] == "E" and not left:
            return keys
        for key, (dx, dy) in MOVES.items():
            step = (pos[0] + dx, pos[1] + dy)
            state = (step, left - {step})
            if cells[step] != "1" and state not in seen:
                seen.add(state)
                queue.append((*state, keys + key))
    raise Failure("クリアできないマップ")


class Game:
    """起動中の so_long と、その画面のあるべき状態。"""

    def __init__(self, env, rows, binary):
        self.env = env
        self.rows = [list(r) for r in rows]
        self.x, self.y = next((x, y) for y, r in enumerate(rows)
                              for x, c in enumerate(r) if c == "P")
        self.rows[self.y][self.x] = "0"
        self.moves = 0
        self.expected = ""
        self.files = tempfile.TemporaryDirectory()
        path = os.path.join(self.files.name, "map.ber")
        with open(path, "w") as f:
            f.write("\n".join(rows) + "\n")
        self.log = os.path.join(self.files.name, "log")
        with open(self.log, "w") as log:
            self.process = subprocess.Popen(
                [binary, path], cwd=ROOT, stdout=log, stderr=log,
                env={**os.environ, "DISPLAY": env.name})
        try:
            self.window = wait_for(self.find_window, "ウィンドウが開く")
            size = (len(rows[0]) * TILE, len(rows) * TILE)
            got = self.window.get_geometry()
            check((got.width, got.height) == size,
                  f"ウィンドウの大きさ {got.width}x{got.height} != {size}")
            self.window.set_input_focus(X.RevertToParent, X.CurrentTime)
            env.display.sync()
            self.check_screen()
        except BaseException:
            self.close()
            raise

    def close(self):
        if self.process.poll() is None:
            self.process.kill()
        self.process.wait()
        self.files.cleanup()

    def output(self):
        with open(self.log) as f:
            return f.read()

    def find_window(self):
        check(self.process.poll() is None,
              f"起動せず終了: {self.output()!r}")
        for window in self.env.display.screen().root.query_tree().children:
            if (window.get_wm_name() == "so_long"
                    and window.get_attributes().map_state == X.IsViewable):
                return window
        return None

    def screenshot(self):
        size = self.window.get_geometry()
        raw = self.window.get_image(0, 0, size.width, size.height,
                                    X.ZPixmap, 0xFFFFFFFF)
        return Image.frombytes("RGB", (size.width, size.height), raw.data,
                               "raw", "BGRX")

    def wrong_tile(self):
        screen = self.screenshot()
        for y, row in enumerate(self.rows):
            for x, tile in enumerate(row):
                if (x, y) == (self.x, self.y):
                    tile = "P"
                image, mask, _ = self.env.assets[tile]
                box = (x * TILE, y * TILE, (x + 1) * TILE, (y + 1) * TILE)
                diff = ImageChops.difference(screen.crop(box), image)
                black = Image.new("RGB", diff.size)
                if Image.composite(diff, black, mask).getbbox():
                    return f"({x},{y}) が {tile!r} の画像と違う"
        return None

    def check_screen(self):
        last = [None]

        def matches():
            last[0] = self.wrong_tile()
            return last[0] is None
        try:
            wait_for(matches, "描画")
        except Failure:
            raise Failure(f"描画が違う: {last[0]}") from None

    def tap(self, keysym):
        d = self.env.display
        code = d.keysym_to_keycode(XK.string_to_keysym(keysym))
        xtest.fake_input(d, X.KeyPress, code)
        xtest.fake_input(d, X.KeyRelease, code)
        d.sync()

    def move(self, key):
        """1歩動かし、出力を確かめる。クリアしたら True を返す。"""
        dx, dy = MOVES[key]
        x, y = self.x + dx, self.y + dy
        self.tap(key)
        if self.rows[y][x] == "1":
            return False
        self.x, self.y = x, y
        if self.rows[y][x] == "C":
            self.rows[y][x] = "0"
        self.moves += 1
        self.expected += f"cnt_moves: {self.moves}\n"
        clear = (self.rows[y][x] == "E"
                 and not any("C" in r for r in self.rows))
        if clear:
            self.expected += "CLEAR!!!\n"
        wait_for(lambda: self.output() == self.expected,
                 f"出力 {self.expected[-30:]!r} (実際 {self.output()[-60:]!r})")
        return clear

    def expect_exit(self, text=""):
        self.expected += text
        wait_for(lambda: self.process.poll() is not None, "終了する")
        check(self.process.returncode == 0,
              f"終了コード {self.process.returncode}")
        check(self.output() == self.expected,
              f"出力 {self.output()!r} != {self.expected!r}")


class Screen:
    """テスト専用の Xephyr 画面。"""

    def __init__(self, assets):
        self.assets = assets

    def __enter__(self):
        reader, writer = os.pipe()
        self.server = subprocess.Popen(
            ["Xephyr", "-displayfd", str(writer), "-screen", SCREEN,
             "-nolisten", "tcp", "-title", "so_long screen test"],
            pass_fds=[writer], stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL)
        os.close(writer)
        with os.fdopen(reader) as f:
            number = f.readline().strip()
        if not number:
            self.server.wait()
            sys.exit("Xephyr を起動できません (DISPLAY を確認してください)")
        self.name = f":{number}"
        try:
            self.display = display.Display(self.name)
        except BaseException:
            self.stop()
            raise
        return self

    def stop(self):
        self.server.terminate()
        self.server.wait()

    def __exit__(self, *_):
        try:
            self.display.close()
        finally:
            self.stop()


SMALL = ["111111", "1P0C01", "1E0001", "111111"]


def test_wasd(game):
    for key in "dsaw":
        game.move(key)
        game.check_screen()


def test_wall(game):
    game.move("w")
    game.move("a")
    time.sleep(0.2)
    check(game.output() == "", f"壁で移動した: {game.output()!r}")
    game.check_screen()


def test_other_key(game):
    for keysym in ("q", "x", "space", "Up"):
        game.tap(keysym)
    time.sleep(0.2)
    check(game.output() == "", f"反応した: {game.output()!r}")
    game.check_screen()


def test_collect(game):
    for key in "dda":
        game.move(key)
        game.check_screen()


def test_goal_before_collect(game):
    check(not game.move("s"), "テストの手順が誤り")
    game.check_screen()
    game.move("d")
    game.check_screen()


def test_escape(game):
    game.tap("Escape")
    game.expect_exit("Exit game\n")


def test_close_button(game):
    d = game.env.display
    event = protocol.event.ClientMessage(
        window=game.window, client_type=d.intern_atom("WM_PROTOCOLS"),
        data=(32, [d.intern_atom("WM_DELETE_WINDOW"), 0, 0, 0, 0]))
    game.window.send_event(event)
    d.sync()
    game.expect_exit("GAME OVER!!!\n")


def test_clear(game):
    keys = solve(game.map)
    for key in keys[:-1]:
        check(not game.move(key), "早すぎるクリア")
        game.check_screen()
    check(game.move(keys[-1]), "クリアしない")
    game.expect_exit()


def test_asset_colors(assets):
    broken = [f"{ASSETS[tile]} に色が未定義の画素が {undefined} 個"
              for tile, (_, _, undefined) in assets.items() if undefined]
    check(not broken, ", ".join(broken))


def report(name, run):
    """run を実行して結果を表示し、成功なら True を返す。"""
    try:
        run()
    except Failure as error:
        print(f"FAIL {name}: {error}", flush=True)
        return False
    print(f"OK   {name}", flush=True)
    return True


def play(env, args, number, test, rows):
    game = Game(env, rows, os.path.abspath(args.bin))
    try:
        game.map = rows
        if args.shots:
            game.screenshot().save(os.path.join(args.shots, f"{number}.png"))
        test(game)
    finally:
        game.close()


def read_map(name):
    with open(os.path.join(ROOT, "maps", name)) as f:
        return f.read().split()


def main():
    parser = argparse.ArgumentParser(description="so_long の実画面テスト")
    parser.add_argument("--bin", default=os.path.join(ROOT, "so_long"))
    parser.add_argument("--shots", help="起動直後の画面を PNG で保存する場所")
    args = parser.parse_args()
    if not os.access(args.bin, os.X_OK):
        sys.exit(f"{args.bin} がありません。先に make してください")
    if args.shots:
        os.makedirs(args.shots, exist_ok=True)
    tests = [
        ("WASD で上下左右に動く", test_wasd, SMALL),
        ("壁には進めない", test_wall, SMALL),
        ("ほかのキーには反応しない", test_other_key, SMALL),
        ("C を取ると床になる", test_collect, SMALL),
        ("C が残っていると E で終わらない", test_goal_before_collect, SMALL),
        ("ESC で終了する", test_escape, SMALL),
        ("閉じるボタンで終了する", test_close_button, SMALL),
        ("sample.ber をクリアできる", test_clear, read_map("sample.ber")),
        ("big.ber をクリアできる", test_clear, read_map("big.ber")),
    ]
    assets = {tile: load_xpm(os.path.join(ROOT, "assets", path))
              for tile, path in ASSETS.items()}
    results = [report("画像の色がすべて定義されている",
                      lambda: test_asset_colors(assets))]
    with Screen(assets) as env:
        for number, (name, test, rows) in enumerate(tests, 1):
            results.append(report(
                name, lambda: play(env, args, number, test, rows)))
    print(f"{sum(results)}/{len(results)} 成功")
    return not all(results)


if __name__ == "__main__":
    sys.exit(main())
