CC = cc
CFLAGS = -Wall -Wextra -Werror
DEPFLAGS = -MMD -MP
NAME = so_long

SRCSDIR = srcs/

MAIN_SRCS = main.c

GAME_SRCS = game/check_args.c \
	game/exit_game.c \
	game/hooks.c \
	game/init_game.c \
	game/run_game.c

MAP_SRCS = map/flood_fill.c \
	map/free_map.c \
	map/get_next_line.c \
	map/load_map.c \
	map/read_map.c \
	map/tile.c \
	map/validate_map.c

GRAPHICS_SRCS = graphics/destroy_graphics.c \
	graphics/draw_map.c \
	graphics/init_graphics.c \
	graphics/load_images.c

PLAYER_SRCS = player/init_player.c \
	player/move_player.c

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

SRCS = $(addprefix $(SRCSDIR), $(MAIN_SRCS) $(GAME_SRCS) $(MAP_SRCS) \
	$(GRAPHICS_SRCS) $(PLAYER_SRCS) $(UTILS_SRCS))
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
