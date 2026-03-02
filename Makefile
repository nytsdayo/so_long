CC = cc
CFLAGS = -Wall -Wextra -Werror
NAME = so_long

SRCSDIR = srcs/

INIT_SRCS = $(wildcard $(SRCSDIR)init/*.c)
INIT_OBJS = $(INIT_SRCS:$(SRCSDIR)%.c=$(SRCSDIR)%.o)

PLAYER_SRCS = $(wildcard $(SRCSDIR)player/*.c)
PLAYER_OBJS = $(PLAYER_SRCS:$(SRCSDIR)%.c=$(SRCSDIR)%.o)

UTILS_SRCS = $(wildcard $(SRCSDIR)utils/*.c)
UTILS_OBJS = $(UTILS_SRCS:$(SRCSDIR)%.c=$(SRCSDIR)%.o)

MAIN_SRC = $(wildcard $(SRCSDIR)*.c)
MAIN_OBJ = $(MAIN_SRC:$(SRCSDIR)%.c=$(SRCSDIR)%.o)

SRCS = $(INIT_SRCS) $(PLAYER_SRCS) $(UTILS_SRCS) $(MAIN_SRC)
OBJS = $(INIT_OBJS) $(PLAYER_OBJS) $(UTILS_OBJS) $(MAIN_OBJ)

LIBFTDIR = Libft
LIBFT = $(LIBFTDIR)/libft.a

MLXDIR = minilibX
MLX = $(MLXDIR)/libmlx.a
MLX_REPO = https://github.com/42Paris/minilibx-linux.git

INCLUDES = -I./includes -I$(LIBFTDIR) -I$(MLXDIR)
LIBS = $(LIBFT) $(MLX)

FRAMEWORKS = -L$(MLXDIR) -lmlx -lXext -lX11 -lm

all:$(LIBS) $(NAME)

$(NAME): $(OBJS) $(LIBS)
	$(CC) $(CFLAGS) $(INCLUDES) $(OBJS) $(LIBS) $(FRAMEWORKS) -o $(NAME) 

$(SRCSDIR)%.o: $(SRCSDIR)%.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(LIBFT):
	$(MAKE) -C $(LIBFTDIR)

$(MLXDIR):
	git clone $(MLX_REPO) $(MLXDIR)

$(MLX): $(MLXDIR)
	$(MAKE) -C $(MLXDIR)

force:
	@true

clean:
	rm -f $(OBJS)
	$(MAKE) -C $(LIBFTDIR) clean
	@if [ -d $(MLXDIR) ]; then $(MAKE) -C $(MLXDIR) clean; fi

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIBFTDIR) fclean
	rm -rf $(MLXDIR)

re: fclean all

.PHONY: all clean fclean re force