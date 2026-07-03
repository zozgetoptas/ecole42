NAME = minishell
CC = cc
CFLAGS = -Wall -Wextra -Werror
LFLAGS = -lreadline

SRC	  = executer.c \
		external_executer.c \
		external_executer_helper.c \
		builtin_executor.c \
		command_executing.c \
		env_handling.c \
		env_setup.c \
		redirection.c \
		redirection_heredoc.c \
		libft_string.c \
		libft_memory.c \
		libft_convert.c \
		libft_split.c \
		cd.c \
		echo.c \
		pwd.c \
		export.c \
		export_utils.c \
		export_helper.c \
		unset.c \
		env.c \
		exit.c \
		lexer.c \
		garbage_col.c \
		pipe_handling.c \
		pipe_utils.c \
		parser.c \
		process_input.c \
		heredoc.c \
		heredoc_child.c \
		signal_handling.c \
		expand.c \
		wait_handling.c \
		wait_handling_helper.c \
		lexer_utils.c \
		parser_utils.c \
		expand_utils.c \
		expand_calc.c \
		process_input_utils.c \
		token_add.c \
		handle_fd.c \
		env_setup_utils.c \
		cd_helpers.c \
		cd_utils.c \
		cmd_executing_utils.c \
		main.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME) $(LFLAGS)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re 