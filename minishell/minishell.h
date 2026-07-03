/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 16:07:51 by cozcelik          #+#    #+#             */
/*   Updated: 2026/05/17 11:29:47 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <signal.h>
# include <sys/types.h>

# define HEREDOC_BUF_SIZE 1024
# define PATH_MAX_SIZE 4096

extern volatile sig_atomic_t	g_signal;

typedef struct s_command
{
	char				*command_name;
	char				**command_args;
	int					input_fd;
	int					output_fd;
	char				*input_filename;
	char				*output_filename;
	int					output_append_mode;
	struct s_command	*next_command;
	int					is_heredoc;
	char				*heredoc_line;
	int					redirection_error;
	int					has_quotes;
	int					is_pipe;
}	t_command;

typedef struct s_env
{
	char			*key;
	char			*key_value;
	int				exit_status;
	struct s_env	*next_env;
}	t_env;

typedef struct s_grabe_col
{
	void				*ptr;
	struct s_grabe_col	*next;
}	t_grabe_col;

typedef struct s_heredoc_args
{
	char				*delimiter;
	struct s_env		*env_list;
	struct s_grabe_col	**garbage;
	int					write_fd;
	int					has_quotes;
}	t_heredoc_args;

typedef struct s_fork_context
{
	int			**pipes;
	int			pipe_count;
	t_env		*env_list;
	char		**envp;
	t_grabe_col	**garbage;
}	t_fork_context;

typedef enum e_token_type
{
	TOK_WORD,
	TOK_PIPE,
	TOK_REDIR_IN,
	TOK_REDIR_OUT,
	TOK_APPEND,
	TOK_HEREDOC
}	t_token_type;

typedef struct s_token
{
	char			*value;
	t_token_type	type;
	struct s_token	*next_token;
	struct s_token	*prev_token;
}	t_token;

void		setup_signal_prompt(void);
t_env		*init_env(char **envp, t_grabe_col **garbage);
void		update_shlvl(t_env **env_list);
void		set_env_value(t_env **env_list, const char *key, const char *value);
t_env		*create_env_node(char *key, char *value);
void		env_add_back(t_env **head, t_env *new_node);
void		free_env_list(t_env *env_list);
int			ft_strcmp(const char *s1, const char *s2);
size_t		ft_strlen(const char *s);
char		**ft_split(char const *s, char c, t_grabe_col **garbage);
char		*ft_strchr(const char *s, int c);
char		*ft_strdup(const char *s, t_grabe_col **garbage);
char		*ft_strjoin(char const *s1, char const *s2, t_grabe_col **garbage);
int			ft_strncmp(const char *s1, const char *s2, size_t n);
char		*ft_substr(char const *s, unsigned int start,
				size_t len, t_grabe_col **garbage);
char		*env_strdup(const char *s1);
char		*ft_itoa_gc(int n, t_grabe_col **garbage);
int			ft_atoi(const char *str);
int			has_quote(char *str);
int			cal_total_len(char *str, t_env *env_list);
int			cal_total_len_heredoc(char *str, t_env *env_list, int is_heredoc);
char		*expand(char *str, t_env *env_list, t_grabe_col **garbage);
char		*expand_heredoc(char *str, t_env *env_list,
				t_grabe_col **garbage, int is_heredoc);
char		*edit_str(char *str);
void		free_env_list(t_env *env_list);	
int			ft_abs(int a);
char		*ft_strncpy(char *dest, const char *src, unsigned int n);
int			my_echo(t_command *command);
int			my_cd(t_command *command, t_env **env_list);
void		update_existing_env(t_env *node, const char *value);
int			my_pwd(t_env *env_list, t_grabe_col **garbage);
int			my_env(t_env *env_list, t_command *command);
int			my_export(t_command *command, t_env **env_list,
				t_grabe_col **garbage);
int			split_and_export(t_command *cmd, int idx, t_env **env_list,
				t_grabe_col **garbage);
char		*extract_key(char *temp, char **val_ptr);
t_env		*create_exported_node(char *key, char *val);
void		append_to_list(t_env *list, t_env *node);
int			my_unset(t_command *command, t_env **env_list);
int			my_exit(t_command *command, t_grabe_col **garbage,
				t_env **env_list);
t_env		*find_env_node(t_env *env_list, const char *key);
char		*find_env_value(t_env *env_list, const char *key);
void		cd_error(const char *arg, const char *msg);
int			execute_chdir_and_update(char *path, t_env **env_list);
void		add_new_env_node(t_env *last_node, const char *key,
				const char *value);
void		build_pwd_from_old(char *curr, const char *prev, const char *path);
void		get_old_pwd(char *prev, t_env *env_list);
char		*find_env_value(t_env *env_list, const char *key);
void		clean_empty_args(t_command *command, t_grabe_col **garbage);
int			executer(t_command *command, t_env **env_list,
				char **envp, t_grabe_col **garbage);
int			execute_builtin(t_command *cmd, t_env **env_list,
				t_grabe_col **garbage);
int			execute_external(t_command *command, t_env **env_list,
				char **envp, t_grabe_col **garbage);
int			check_path_is_directory(char *cmd_path);
int			check_path_executable(char *cmd_path);
int			is_direct_path(const char *cmd);
int			handle_direct_path_error(const char *cmd);
void		close_fds(t_command *command);
void		clean_empty_args(t_command *command, t_grabe_col **garbage);
int			is_builtin(char *cmd_name);
char		*find_command_path(char *command, char **envp,	
				t_grabe_col **garbage);
int			count_env_vars(t_env *env_list);
char		*create_env_str(t_env *node, t_grabe_col **garbage);
char		**create_env_arr(t_env *env_list, t_grabe_col **garbage);
int			handle_redirections(t_command *command);
int			handle_heredoc(t_command *command);
void		clear_garbage_collector(t_grabe_col **garbage);
void		add_garbage_collector(void *ptr, t_grabe_col **garbage);
void		*ft_malloc(size_t size, t_grabe_col **garbage);
t_command	*process_input(t_grabe_col **garbage,
				t_env *env_list);
void		update_command_args_with_split(t_command *cmd,
				t_grabe_col **garbage);
t_token		*lexer(char *input, t_grabe_col **garbage, t_env *env_list);
t_command	*expander(t_command *command, t_env *env_list,
				t_grabe_col **garbage);
t_command	*parser(t_token *tokens,
				t_grabe_col **garbage, t_env *env_list);
int			is_only_space(char *str);
int			is_true(char *str);
int			get_matrix_len(char **matrix);
int			pipe_syntax(t_token *tokens, t_env *env_list);
int			syntax_error(t_token *tokens, t_env *env_list);
void		ft_add_token(t_token **tokens, char *value,
				t_token_type type, t_grabe_col **garbage);
int			get_args_count(t_token *temp);
t_token		*move_to_next_pipe(t_token *token);
t_command	*init_command(t_grabe_col **garbage);
void		handle_fd(t_token *token, t_grabe_col **garbage, t_command *cmd,
				t_env *env_list);
void		set_redirection_files(t_token *token, t_grabe_col **garbage,
				t_command *cmd, t_env *env_list);
int			cal_total_len(char *str, t_env *env_list);
int			copy_env_val(char *dest, char *var_name,
				size_t var_len, t_env *env_list);
int			ft_isalnum(char c);
int			get_env_val_len(char *var_name, int name_len, t_env *env_list);
void		toggle_quotes(char c, int *in_squote, int *in_dquote);
char		**init_expand_vars(char *str, int *idx, int len,
				t_grabe_col **garbage);
int			execute_pipe_commands(t_command *command, t_env **env_list,
				char **envp, t_grabe_col **garbage);
int			count_pipes(t_command *command);
void		close_all_pipes(int *pipes[], int pipe_count);
int			handle_parent_process(pid_t pid);
void		setup_input_redirection(t_command *cmd, int *pipes[],
				int cmd_index, t_grabe_col **garbage);
void		setup_output_redirection(t_command *cmd, int *pipes[],
				int cmd_index, int pipe_count);
void		setup_child_redirections(t_command *cmd, int *pipes[], int info[2],
				t_grabe_col **garbage);
void		execute_child_process(t_command *cmd, t_env **env_list,
				char **envp, t_grabe_col **garbage);
int			wait_for_children(int child_count, pid_t last_pid);
void		setup_child_signals(void);
void		execute_builtin_child(t_command *cmd, t_env **env_list,
				t_grabe_col **garbage);
void		execute_external_child(t_command *cmd, t_env **env_list,
				char **envp, t_grabe_col **garbage);
int			heredoc_with_fork(char *end_line, t_command *command,
				t_grabe_col **garbage, t_env *env_list);
void		heredoc_read_loop(t_heredoc_args *args);
void		handle_fd(t_token *token, t_grabe_col **garbage, t_command *cmd,
				t_env *env_list);

#endif