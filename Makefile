MAKEFLAGS			+= --no-print-directory

# ------------------ PROJECT NAME ----------------- #
NAME				:= miniRT
NAME_DEBUG			:= miniRT_debug

# ---------------------- MODE -------------------- #
MODE				?= release

# ------------------- CONSTANTS ------------------- #
CC					:= cc
AS					:= as
MKDIRP				:= mkdir -p
RMF					:= rm -f
RMRF				:= rm -rf

# ------------------- SHELL CMDS ------------------ #
OS					:= $(shell uname)
IS_CLANG			:= $(shell $(CC) -dM -E - </dev/null | grep -q '__clang__' && echo clang)
IS_GCC				:= $(shell $(CC) -dM -E - </dev/null | grep -q '__GNUC__' && echo gcc)

# ------------------- DIRECTORIES ----------------- #
HDR					:= include
SRC					:= src
OBJ					:= obj
DEP					:= dep
ASM					:= asm
LIB					:= src/lib

LIBFT				:= libft
LIBMLX				:= minilibx-linux

# ------------------- LIBRARIES ------------------- #
LFT					:= libft.a
LMLX				:= libmlx.a

LIBFT_A				:= $(LIB)/$(LIBFT)/$(LFT)
LIBMLX_A			:= $(LIB)/$(LIBMLX)/$(LMLX)

# ------------------- COMPILER -------------------- #
ifeq ($(IS_CLANG),clang)
	COMPILER		:= clang
else ifeq ($(IS_GCC),gcc)
	COMPILER		:= gcc
else
	$(error Unsupported compiler. Use clang or gcc)
endif

# --------------------- FLAGS --------------------- #
CFLAGS				:= -Wall -Wextra -Werror \
					   -Wno-error=incompatible-pointer-types \
					   -std=gnu11

ifeq ($(MODE),debug)
	CFLAGS			+= -O0 -g3 -fsanitize=address,undefined
else ifeq ($(MODE),release)
	CFLAGS			+= -O3 -g
else
	$(error Invalid MODE: $(MODE))
endif

CPPFLAGS			:= -I$(HDR) -I$(LIB)/$(LIBFT)/include \
					   -I$(LIB)/$(LIBMLX)

LDLIBS				:= $(LIBMLX_A) $(LIBFT_A) -lXext -lX11 -lm

# --------------------- SOURCES ------------------- #
SOURCES				:= \
	$(SRC)/core/main.c \
	$(SRC)/core/canva.c \
	$(SRC)/core/world.c \
	$(SRC)/core/handler.c \
	$(SRC)/camera/camera.c \
	$(SRC)/color/color.c \
	$(SRC)/light/light.c \
	$(SRC)/matrix/matrix.c \
	$(SRC)/parser/parser.c \
	$(SRC)/ray/ray.c \
	$(SRC)/ray/normal.c \
	$(SRC)/render/render.c \
	$(SRC)/render/transformation.c \
	$(SRC)/tuple/tuple.c

# -------------------- OBJECTS -------------------- #
OBJ_DIR				:= $(OBJ)/$(MODE)/
OBJECTS				:= $(patsubst $(SRC)/%.c,$(OBJ_DIR)%.o,$(SOURCES))
DEPENDENCES			:= $(OBJECTS:.o=.d)

# ---------------------- RULES --------------------- #
.PHONY: all debug build clean fclean re

all:
	$(MAKE) build MODE=release

debug:
	$(MAKE) build MODE=debug

build: $(NAME)

ifeq ($(MODE),debug)
TARGET				:= $(NAME_DEBUG)
else
TARGET				:= $(NAME)
endif

build: $(TARGET)

$(TARGET): $(OBJECTS) $(LIBFT_A) $(LIBMLX_A)
	$(CC) $(CFLAGS) $(OBJECTS) $(LDLIBS) -o $@

# ------------------- COMPILATION ------------------ #
$(OBJ_DIR)%.o: $(SRC)/%.c
	$(MKDIRP) $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) \
		-save-temps=obj \
		-MMD -MP -MF $(@:.o=.d) -MT $@ \
		-c $< -o $@

# ------------------- LIBRARIES -------------------- #
$(LIBFT_A):
	$(MAKE) -C $(LIB)/$(LIBFT)

$(LIBMLX_A):
	$(MAKE) -C $(LIB)/$(LIBMLX)

# ---------------------- CLEAN --------------------- #
clean:
	$(RMRF) $(OBJ)
	$(MAKE) clean -C $(LIB)/$(LIBFT)
	$(MAKE) clean -C $(LIB)/$(LIBMLX)

fclean: clean
	$(RMF) $(NAME) $(NAME_DEBUG)
	$(MAKE) fclean -C $(LIB)/$(LIBFT)

re: fclean all

-include $(DEPENDENCES)