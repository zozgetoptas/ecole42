NAME := cub3D
NAME_BONUS := cub3D_BONUS

CC := cc
RM := rm -rf
CFLAGS := -Wall -Wextra -Werror
CPPFLAGS := -Iinclude -Iminilibx-linux

MLX_DIR := minilibx-linux
MLX := $(MLX_DIR)/libmlx.a
MLX_FLAGS := -L$(MLX_DIR) -lmlx -lXext -lX11 -lm -lbsd

MANDATORY_BIN := $(NAME)
BONUS_BIN := $(NAME_BONUS)

MANDATORY_SOURCES := \
	src/core/main.c \
	src/core/close.c \
	src/core/lifecycle.c \
	src/util/string_basic.c \
	src/util/string_alloc.c \
	src/util/memory.c \
	src/util/errors.c \
	src/parse/blob_storage.c \
	src/parse/document_read.c \
	src/parse/document_lines.c \
	src/parse/document_free.c \
	src/parse/manifest.c \
	src/parse/directive_scan.c \
	src/parse/texture_parse.c \
	src/parse/color_parse.c \
	src/parse/map_detect.c \
	src/parse/map_build.c \
	src/parse/map_validate.c \
	src/parse/camera.c \
	src/render/graphics.c \
	src/render/pixel.c \
	src/render/beam_setup.c \
	src/render/beam_trace.c \
	src/render/column.c \
	src/render/render.c \
	src/input/keys.c \
	src/input/events.c \
	src/input/movement.c \
	src/input/rotation.c \
	src/input/clock.c \
	src/input/movement_policy.c \
	src/render/feature_overlay.c \
	src/render/wall_tone.c

BONUS_SOURCES := \
	src/core/main.c \
	src/core/close.c \
	src/core/lifecycle.c \
	src/util/string_basic.c \
	src/util/string_alloc.c \
	src/util/memory.c \
	src/util/errors.c \
	src/parse/blob_storage.c \
	src/parse/document_read.c \
	src/parse/document_lines.c \
	src/parse/document_free.c \
	src/parse/manifest.c \
	src/parse/directive_scan.c \
	src/parse/texture_parse.c \
	src/parse/color_parse.c \
	src/parse/map_detect.c \
	src/parse/map_build.c \
	src/parse/map_validate.c \
	src/parse/camera.c \
	src/render/graphics.c \
	src/render/pixel.c \
	src/render/beam_setup.c \
	src/render/beam_trace.c \
	src/render/column.c \
	src/render/render.c \
	src/input/keys.c \
	src/input/events.c \
	src/input/movement.c \
	src/input/rotation.c \
	src/input/clock.c \
	src/input/movement_policy_bonus.c \
	src/render/feature_overlay_bonus.c \
	src/render/wall_tone_bonus.c

MANDATORY_OBJECTS := $(MANDATORY_SOURCES:.c=.o)
BONUS_OBJECTS := $(BONUS_SOURCES:.c=.o)

all: mandatory

mandatory: $(MANDATORY_BIN)

bonus: $(BONUS_BIN)

$(MANDATORY_BIN): $(MLX) $(MANDATORY_OBJECTS)
	$(CC) $(CFLAGS) $(MANDATORY_OBJECTS) $(MLX_FLAGS) -o $@

$(BONUS_BIN): $(MLX) $(BONUS_OBJECTS)
	$(CC) $(CFLAGS) $(BONUS_OBJECTS) $(MLX_FLAGS) -o $@

$(MLX):
	$(MAKE) -C $(MLX_DIR)

%.o: %.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	$(RM) $(MANDATORY_OBJECTS)
	$(MAKE) -C $(MLX_DIR) clean

fclean: clean
	$(RM) $(NAME)

clean_bonus: clean
	$(RM) $(BONUS_OBJECTS)

fclean_bonus: clean_bonus
	$(RM) $(NAME_BONUS)

re: fclean all

re_bonus: fclean_bonus bonus

.PHONY: all clean fclean re bonus clean_bonus fclean_bonus re_bonus
