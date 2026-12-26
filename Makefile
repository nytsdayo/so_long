CC = cc
CFLAGS = -Wall -Wextra -Werror
NAME = so_long

SRCSDIR = srcs/

INIT_SRCS = $(wildcard $(SRCSDIR)init/*.c)
INIT_OBJS = $(INIT_SRCS:$(SRCSDIR)%.c=$(SRCSDIR)%.o)

MAP_SRCS = $(wildcard $(SRCSDIR)map/*.c)
MAP_OBJS = $(MAP_SRCS:$(SRCSDIR)%.c=$(SRCSDIR)%.o)

PLAYER_SRCS = $(wildcard $(SRCSDIR)player/*.c)
PLAYER_OBJS = $(PLAYER_SRCS:$(SRCSDIR)%.c=$(SRCSDIR)%.o)

UTILS_SRCS = $(wildcard $(SRCSDIR)utils/*.c)
UTILS_OBJS = $(UTILS_SRCS:$(SRCSDIR)%.c=$(SRCSDIR)%.o)

IMAGE_SRCS = $(wildcard $(SRCSDIR)image/*.c)
IMAGE_OBJS = $(IMAGE_SRCS:$(SRCSDIR)%.c=$(SRCSDIR)%.o)

MAIN_SRC = $(wildcard $(SRCSDIR)*.c)
MAIN_OBJ = $(MAIN_SRC:$(SRCSDIR)%.c=$(SRCSDIR)%.o)

SRCS = $(INIT_SRCS) $(MAP_SRCS) $(PLAYER_SRCS) $(UTILS_SRCS) $(IMAGE_SRCS) $(MAIN_SRC)
OBJS = $(INIT_OBJS) $(MAP_OBJS) $(PLAYER_OBJS) $(UTILS_OBJS) $(IMAGE_OBJS) $(MAIN_OBJ)

MLXDIR = minilibX
MLX = $(MLXDIR)/libmlx.a
MLX_REPO = https://github.com/42Paris/minilibx-linux.git

INCLUDES = -I./includes -I$(MLXDIR)

FRAMEWORKS = -L$(MLXDIR) -lmlx -lXext -lX11 -lm

all: $(MLX) $(NAME)

$(NAME): $(OBJS) $(MLX)
	$(CC) $(CFLAGS) $(INCLUDES) $(OBJS) $(MLX) $(FRAMEWORKS) -o $(NAME)

$(SRCSDIR)%.o: $(SRCSDIR)%.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(MLXDIR):
	git clone $(MLX_REPO) $(MLXDIR)

$(MLX): $(MLXDIR)
	$(MAKE) -C $(MLXDIR)

force:
	@true

clean:
	rm -f $(OBJS)
	@if [ -d $(MLXDIR) ]; then $(MAKE) -C $(MLXDIR) clean; fi

fclean: clean
	rm -f $(NAME)
	rm -rf $(MLXDIR)

re: fclean all

.PHONY: all clean fclean re force
