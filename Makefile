NAME = miniRT

CC = gcc
CFLAGS = -Wall -Wextra -Werror
INCLUDES = -Iinclude -Isrc/lib/libft/include \
           -Isrc/lib/minilibx-linux

MLX_DIR = src/lib/minilibx-linux/
MLX = $(MLX_DIR)libmlx.a

LIBFT_DIR = src/lib/libft/
LIBFT = $(LIBFT_DIR)libft.a

MATH = -lm
MLX_FLAGS = -lXext -lX11

SRCS = src/core/main.c \
       src/core/canva.c \
       src/core/world.c \
       src/camera/camera.c \
       src/color/color.c \
       src/light/light.c \
       src/matrix/matrix.c \
       src/parser/parser.c \
       src/point/point.c \
       src/ray/ray.c \
       src/render/render.c \
       src/render/transformation.c \
       src/tuple/tuple.c \
	   src/ray/normal.c \
       src/vec3/vec3.c

OBJ_DIR = obj/
OBJS = $(SRCS:src/%.c=$(OBJ_DIR)%.o)
DEPS = $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(MLX)
	$(CC) $(OBJS) $(LIBFT) $(MLX) \
		$(MLX_FLAGS) $(MATH) -o $(NAME)

$(OBJ_DIR)%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -MMD -MP -c $< -o $@

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(MLX):
	$(MAKE) -C $(MLX_DIR)

clean:
	rm -rf $(OBJ_DIR)
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(MLX_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

-include $(DEPS)

.PHONY: all clean fclean re
