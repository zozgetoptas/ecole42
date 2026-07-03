*This project has been created as part of the 42 curriculum by ztoptas, cozcelik.*

## Description

**minishell** is a minimalist Unix shell implementation built as part of the 42 curriculum. It replicates the core behavior of `bash`, providing an interactive command-line environment where users can execute programs, chain commands with pipes, redirect I/O, and manage environment variables.

The goal is to understand how shells work under the hood: tokenizing and parsing user input, managing processes with `fork`/`exec`, manipulating file descriptors, and handling signals correctly.

## Instructions

### Requirements

- GCC or Clang compiler
- GNU Readline library
- Unix-like environment (Linux or macOS)

### Compilation

```bash
make        # Build the project
make re     # Clean and rebuild
make clean  # Remove object files
make fclean # Remove all generated files
```

### Execution

```bash
./minishell
```

### Usage Examples

```bash
minishell$ echo "Hello, World!"
Hello, World!
minishell$ export MY_VAR=42
minishell$ echo $MY_VAR
42
minishell$ ls | grep ".c" > output.txt
minishell$ cat << EOF
> heredoc line
> EOF
minishell$ exit
```

## Features

- Interactive prompt with readline (line editing, history)
- Built-in commands: `cd`, `echo`, `pwd`, `export`, `unset`, `env`, `exit`
- External command execution via `PATH` resolution
- Pipes (`|`) for chaining commands
- Redirections: `<`, `>`, `>>`
- Heredoc (`<<`) with variable expansion
- Environment variable expansion (`$VAR`, `$?`)
- Single and double quote handling
- `SIGINT` / `SIGQUIT` signal handling
- Custom garbage collector for memory management

## Technical Choices

- **Recursive descent parser** for readable, maintainable parsing logic
- **Token-based lexer** that converts raw input into discrete tokens before parsing
- **Fork/exec model** for all external command execution
- **Custom garbage collector** that tracks all allocations and frees them on exit or error, preventing memory leaks without manual cleanup at every exit point
- **Direct file descriptor manipulation** for pipe and redirection setup before `exec`

## Resources

### Documentation

- [POSIX Shell Command Language](https://pubs.opengroup.org/onlinepubs/9699919799/utilities/V3_chap02.html)
- [GNU Bash Reference Manual](https://www.gnu.org/software/bash/manual/)
- [fork(2) — Linux man page](https://man7.org/linux/man-pages/man2/fork.2.html)
- [signal(7) — Linux man page](https://man7.org/linux/man-pages/man7/signal.7.html)
- [GNU Readline Documentation](https://tiswww.case.edu/php/chet/readline/readline.html)

### Articles & Tutorials

- *Writing a Shell in C* — common systems programming reference
- *Lexer and Parser Design* — compiler construction fundamentals
- *Memory Management Patterns in C*

### AI Usage

AI  was used as a reference and debugging aid in the following areas:

- **Architecture design**: Structuring the lexer → parser → expander → executor pipeline and designing the token/AST representation
- **Built-in commands**: Implementing `cd`, `export`, `unset` with correct environment handling and exit status tracking
- **Variable expansion**: Algorithm for `$VAR` / `$?` detection and the quote-aware expansion logic
- **Heredoc**: Parsing heredoc syntax, delimiter matching, and variable expansion with quote handling
- **Memory management**: Designing the garbage collector and planning cleanup on all exit paths
- **Signal handling**: Correct `SIGINT`/`SIGQUIT` behavior in parent and child processes
- **Testing**: Generating edge-case test inputs and comparing behavior against bash