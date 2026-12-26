CC = cc
CFLAGS = -Wall -Wextra -Werror
DEPFLAGS = -MMD -MP
NAME = so_long

SRCSDIR = srcs/

MAIN_SRCS = main.c

PARSE_SRCS = parse/get_next_line.c \
	parse/has_unreachable_tile.c \
	parse/is_invalid_map.c \
	parse/parse_args.c \
	parse/parse_map.c \
	parse/read_map.c

GAME_SRCS = game/exit_game.c \
	game/free_game.c \
	game/run_game.c \
	game/set_hooks.c \
	game/setup_game.c

MAP_SRCS = map/count_tile.c \
	map/find_tile.c \
	map/free_map.c \
	map/get_map.c

GRAPHICS_SRCS = graphics/destroy_graphics.c \
	graphics/draw_image.c \
	graphics/draw_map.c \
	graphics/load_images.c \
	graphics/open_window.c

PLAYER_SRCS = player/move_player.c

UTILS_SRCS = utils/ft_calloc.c \
	utils/ft_cnt_col.c \
	utils/ft_cnt_row.c \
	utils/ft_count_char.c \
	utils/ft_memcpy.c \
	utils/ft_memset.c \
	utils/ft_putchar_fd.c \
	utils/ft_putnbr_fd.c \
	utils/ft_putstr_fd.c \
	utils/ft_realloc.c \
	utils/ft_strchr.c \
	utils/ft_strdup.c \
	utils/ft_strjoin.c \
	utils/ft_strlen.c \
	utils/ft_strnstr.c \
	utils/put_error.c

SRCS = $(addprefix $(SRCSDIR), $(MAIN_SRCS) $(PARSE_SRCS) $(GAME_SRCS) \
	$(MAP_SRCS) $(GRAPHICS_SRCS) $(PLAYER_SRCS) $(UTILS_SRCS))
OBJS = $(SRCS:.c=.o)
DEPS = $(OBJS:.o=.d)

MLXDIR = minilibX
MLX = $(MLXDIR)/libmlx.a
MLX_REPO = https://github.com/42Paris/minilibx-linux.git

INCLUDES = -I./includes -I$(MLXDIR)
LIBS = -L$(MLXDIR) -lmlx -lXext -lX11 -lm

all: $(NAME)

$(NAME): $(OBJS) $(MLX)
	$(CC) $(CFLAGS) $(OBJS) $(LIBS) -o $(NAME)

$(SRCSDIR)%.o: $(SRCSDIR)%.c | $(MLX)
	$(CC) $(CFLAGS) $(DEPFLAGS) $(INCLUDES) -c $< -o $@

$(MLXDIR):
	git clone $(MLX_REPO) $(MLXDIR)

$(MLX): | $(MLXDIR)
	$(MAKE) -C $(MLXDIR)

clean:
	rm -f $(OBJS) $(DEPS)
	@if [ -d $(MLXDIR) ]; then $(MAKE) -C $(MLXDIR) clean; fi

fclean: clean
	rm -f $(NAME)
	rm -rf $(MLXDIR)

re: fclean
	$(MAKE) all

-include $(DEPS)

.PHONY: all clean fclean re
