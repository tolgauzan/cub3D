NAME = libft.a
CC = cc
CFLAGS = -Wall -Wextra -Werror
RM = rm -f
AR = ar rcs
SRC = \
	ft_memcpy.c ft_isdigit.c ft_strlen.c ft_strlcpy.c \
	ft_strchr.c ft_strrchr.c ft_strncmp.c ft_calloc.c ft_substr.c \
	ft_strdup.c ft_strtrim.c ft_putchar_fd.c ft_putstr_fd.c

OBJ = $(SRC:.c=.o)

RESET = \033[0m
GREEN = \033[32m
YELLOW = \033[33m
BLUE = \033[34m
CLEAR = \033[K

all: $(NAME)

%.o: %.c
	@$(CC) $(CFLAGS) -c $< -o $@
	@printf "\r$(CLEAR)$(YELLOW) 🚧 Compiling Libft: $(BLUE)$<$(RESET)"

$(NAME): $(OBJ)
	@$(AR) $(NAME) $(OBJ)
	@printf "\r$(CLEAR)$(GREEN) ✔ 📚 Libft library created!$(RESET)\n"

clean:
	@$(RM) $(OBJ)
	@echo "$(GREEN) ✔ 🧹 Libft object files cleaned$(RESET)"

fclean:
	@$(RM) $(OBJ)
	@$(RM) $(NAME)
	@echo "$(GREEN) ✔ 🧹 Libft static library cleaned$(RESET)"

re: fclean all
	@echo "$(GREEN) ✔ 🛠️ Libft rebuilt$(RESET)"

.PHONY: all clean fclean re
