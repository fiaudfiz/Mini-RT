NAME        := miniRT
NAME_DEBUG  := miniRT_debug

CC          := gcc
MAKE        := make
RM          := rm -f
RMRF        := rm -rf
MKDIR       := mkdir -p

MODE        ?= release
PLATFORM    := $(shell uname -s)

SRC_DIR     := src
INC_DIR     := include
OBJ_DIR     := obj/$(MODE)
TEST_DIR    := test/integration

LIB_DIR     := src/lib
LIBFT_DIR   := $(LIB_DIR)/libft
MLX_ROOT    := $(LIB_DIR)/minilibx

LIBFT       := $(LIBFT_DIR)/libft.a

SOURCES     := \
	$(SRC_DIR)/core/main3.c \
	$(SRC_DIR)/core/canva.c \
	$(SRC_DIR)/core/world.c \
	$(SRC_DIR)/core/handler.c \
	$(SRC_DIR)/camera/camera.c \
	$(SRC_DIR)/color/color.c \
	$(SRC_DIR)/light/light.c \
	$(SRC_DIR)/light/shadow.c \
	$(SRC_DIR)/matrix/matrix.c \
	$(SRC_DIR)/parser/parser.c \
	$(SRC_DIR)/parser/atod_dfa.c \
	$(SRC_DIR)/parser/pars_halpers.c \
	$(SRC_DIR)/parser/parse_fields.c \
	$(SRC_DIR)/parser/parse_elements.c \
	$(SRC_DIR)/parser/parse_shapes.c \
	$(SRC_DIR)/parser/scene_add.c \
	$(SRC_DIR)/parser/scene_shapes.c \
	$(SRC_DIR)/parser/parce_scene.c \
	$(SRC_DIR)/parser/parce_file.c \
	$(SRC_DIR)/ray/ray.c \
	$(SRC_DIR)/ray/normal.c \
	$(SRC_DIR)/render/render.c \
	$(SRC_DIR)/render/transformation.c \
	$(SRC_DIR)/ray/sphere_cache.c \
	$(SRC_DIR)/ray/shape_hit.c \
	$(SRC_DIR)/ray/closest.c \
	$(SRC_DIR)/render/shape_box.c \
	$(SRC_DIR)/light/shadow.c \
	$(SRC_DIR)/matrix/create_matrix.c \
	$(SRC_DIR)/matrix/matrix_operations.c


OBJECTS     := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))
DEPENDENCES := $(OBJECTS:.o=.d)

# Compiler flags
CFLAGS      := -Wall -Wextra -Werror -std=gnu11 -march=native -fno-math-errno -fno-trapping-math -ffp-contract=fast -fopt-info-vec-all=vec-report.txt
CPPFLAGS    := -I$(INC_DIR) -I$(LIBFT_DIR)/include
LDFLAGS     :=
LDLIBS      := $(LIBFT)

ifeq ($(PLATFORM),Linux)
	MLX_DIR    := $(MLX_ROOT)/minilibx-linux
	MLX_LIB    := $(MLX_DIR)/libmlx.a
	CPPFLAGS   += -I$(MLX_DIR)
	LDLIBS     += $(MLX_LIB) -lXext -lX11 -lm -lz
else ifeq ($(PLATFORM),Darwin)
	MLX_DIR    := $(MLX_ROOT)/minilibx_macos_metal/minilibx_mms_20200219
	MLX_LIB    := $(MLX_DIR)/libmlx.dylib
	CPPFLAGS   += -I$(MLX_DIR)
	LDLIBS     += $(MLX_LIB) -lz
	LDFLAGS += -Wl,-rpath,@executable_path/$(MLX_DIR)
	LDLIBS     += -framework Cocoa -framework Metal -framework MetalKit -framework QuartzCore
else
	$(error Unsupported platform: $(PLATFORM))
endif

ifeq ($(MODE),debug)
	CFLAGS += -O0 -g3 -g -fno-omit-frame-pointer
#	LDFLAGS += -fsanitize=address,undefined
	TARGET := $(NAME_DEBUG)
else
	CFLAGS += -O3 -g
	TARGET := $(NAME)
endif

CFLAGS += -save-temps=obj

.PHONY: all build debug release clean fclean re test test_debug test_render

all: release

release:
	$(MAKE) MODE=release build

debug:
	$(MAKE) MODE=debug build

build: $(TARGET)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@$(MKDIR) $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -MF $(@:.o=.d) -c $< -o $@

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(MLX_LIB):
	$(MAKE) -C $(MLX_DIR)

$(TARGET): $(OBJECTS) $(LIBFT) $(MLX_LIB)
	$(CC) $(LDFLAGS) $(OBJECTS) $(LDLIBS) -o $@

-include $(DEPENDENCES)

test: release
	./$(TEST_DIR)/test_errors.sh ./$(NAME)

test_debug: debug
	./$(TEST_DIR)/test_errors.sh ./$(NAME_DEBUG)

test_render: release
	./$(TEST_DIR)/run_scenes.sh ./$(NAME)

clean:
	$(RMRF) obj
	$(MAKE) -C $(LIBFT_DIR) clean
	@if [ -f "$(MLX_DIR)/Makefile" ]; then $(MAKE) -C $(MLX_DIR) clean; fi

fclean: clean
	$(RM) $(NAME) $(NAME_DEBUG)

re: fclean all
