NAME = cub3D
CC = cc
CFLAGS = -Wall -Wextra -Werror

SRC_DIR = ./srcs
OBJ_DIR = ./objs
INC_DIR = ./includes
LIBFT_DIR = ./libs/libft
MLX_DIR = ./libs/minilibx-linux
LIBFT_FILE = $(LIBFT_DIR)/libft.a
LIBMLX_FILE = $(MLX_DIR)/libmlx.a
INCLUDES = -I$(INC_DIR) -I$(INC_DIR)/structs -I$(MLX_DIR) -I$(LIBFT_DIR)
LIBFT_FLAGS = -L$(LIBFT_DIR) -lft
MLX_FLAGS = -L$(MLX_DIR) -lmlx -lX11 -lXext -lm
LIBS = $(LIBFT_FLAGS) $(MLX_FLAGS)

RESET = \033[0m
GREEN = \033[32m
YELLOW = \033[33m
BLUE = \033[34m
CLEAR = \033[K

SRC = \
	$(SRC_DIR)/main.c \
	$(SRC_DIR)/gc/gc_alloc.c \
	$(SRC_DIR)/gc/gc_exit.c \
	$(SRC_DIR)/gc/gc_fd.c \
	$(SRC_DIR)/error/print_error.c \
	$(SRC_DIR)/parse/utils/char_utils.c \
	$(SRC_DIR)/parse/utils/str_utils.c \
	$(SRC_DIR)/parse/utils/gc_split.c \
	$(SRC_DIR)/parse/utils/gc_gnl.c \
	$(SRC_DIR)/parse/valid/valid_file.c \
	$(SRC_DIR)/parse/valid/valid_map.c \
	$(SRC_DIR)/parse/valid/valid_parse.c \
	$(SRC_DIR)/parse/map_normalize.c \
	$(SRC_DIR)/parse/parse_element.c \
	$(SRC_DIR)/parse/parse_map_utils.c \
	$(SRC_DIR)/parse/parse_file.c \
	$(SRC_DIR)/core/utils/core_utils.c \
	$(SRC_DIR)/core/utils/time_utils.c \
	$(SRC_DIR)/core/utils/vector_utils.c \
	$(SRC_DIR)/core/event/game_loop.c \
	$(SRC_DIR)/core/init/init_game.c \
	$(SRC_DIR)/core/init/init_player.c \
	$(SRC_DIR)/core/init/init_frame_textures.c \
	$(SRC_DIR)/core/init/init_map_colors_time.c \
	$(SRC_DIR)/core/move/move_player.c \
	$(SRC_DIR)/core/render/render.c \
	$(SRC_DIR)/core/render/raycast.c \
	$(SRC_DIR)/core/render/draw.c \
	$(SRC_DIR)/core/render/texture_mapping.c

OBJ = $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(LIBFT_FILE) $(LIBMLX_FILE) $(OBJ)
	@printf "\r$(CLEAR)$(YELLOW) 🔗 Linking $(NAME)...$(RESET)"
	@$(CC) $(CFLAGS) $(OBJ) $(LIBS) -o $(NAME)
	@printf "\r$(CLEAR)$(GREEN) ✔ 🏁 $(NAME) executable created!$(RESET)\n"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@if [ ! -d $(OBJ_DIR) ]; then printf "\r$(CLEAR)$(YELLOW) Configuring cub3D...$(RESET)\n"; fi
	@mkdir -p $(@D)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@
	@printf "\r$(CLEAR)$(YELLOW) 🚧 Compiling: $(BLUE)$<$(RESET)"

$(LIBFT_FILE):
	@printf "\r$(CLEAR)$(YELLOW) Configuring LibFT...$(RESET)\n"
	@make --no-print-directory -C $(LIBFT_DIR)

$(LIBMLX_FILE):
	@printf "\r$(CLEAR)$(YELLOW) Configuring MinilibX...$(RESET)\n"
	@make --no-print-directory -C $(MLX_DIR)

clean:
	@make --no-print-directory -C $(LIBFT_DIR) clean
	@make --no-print-directory -C $(MLX_DIR) clean
	@rm -rf $(OBJ_DIR)
	@echo "$(GREEN) ✔ 🧹 Cub3D object files cleaned$(RESET)"

fclean: clean
	@make --no-print-directory -C $(LIBFT_DIR) fclean
	@rm -f $(NAME)
	@echo "$(GREEN) ✔ 🧹 $(NAME) executable cleaned$(RESET)"

re: fclean all
	@echo "$(GREEN) ✔ 🛠️ Project rebuilt!$(RESET)"

norm:
	@echo "$(BLUE) ✔ Running norminette...$(RESET)"
	@norminette $(LIBFT_DIR) $(INC_DIR) $(SRC_DIR)
	@echo "$(GREEN) ✔ All files have been checked$(RESET)"

run: $(NAME)
	@echo "$(BLUE) ✔ Running $(NAME)...$(RESET)"
	@./$(NAME) assets/maps/map.cub

.PHONY: all clean fclean re norm run