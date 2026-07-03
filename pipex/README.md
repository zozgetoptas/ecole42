# Pipex

A C implementation that simulates Unix shell pipes, demonstrating process management, file I/O redirection, and inter-process communication.

## Overview

**Pipex** is a recreation of the shell pipe mechanism (`|`) in C. It takes an input file, executes two commands in sequence with piped communication between them, and writes the result to an output file.

This project demonstrates system-level concepts including:
- Process creation with `fork()`
- Inter-process communication with pipes
- File descriptor manipulation with `dup2()`
- Command execution with `execve()`
- Process synchronization with `waitpid()`

## Usage

```bash
./pipex <infile> <cmd1> <cmd2> <outfile>
```

This command is equivalent to:
```bash
< infile cmd1 | cmd2 > outfile
```

### Example

```bash
./pipex data.txt "cat" "wc -l" result.txt
```

This reads `data.txt`, passes it through `cat`, counts the lines with `wc -l`, and writes the result to `result.txt`.

## Project Structure

- **pipex.c** - Main entry point, process creation and management
- **execution.c** - Command execution logic
- **helpers.c** - Utility functions for path resolution and error handling
- **pipex.h** - Function declarations and header guards
- **libft/** - Custom C library with utility functions
- **Makefile** - Build configuration

## Building

### Compile the project:
```bash
make
```

### Clean build artifacts:
```bash
make clean          # Remove .o files
make fclean         # Remove executable and .o files
make re             # Full rebuild
```

## How It Works

1. **Validation**: Checks for exactly 4 command-line arguments
2. **Pipe Creation**: Creates a pipe for inter-process communication
3. **First Child Process**:
   - Opens the input file for reading
   - Redirects file descriptor 0 (stdin) to the input file
   - Redirects file descriptor 1 (stdout) to the pipe's write end
   - Executes the first command
4. **Second Child Process**:
   - Redirects file descriptor 0 (stdin) to the pipe's read end
   - Opens/creates the output file for writing
   - Redirects file descriptor 1 (stdout) to the output file
   - Executes the second command
5. **Parent Process**:
   - Closes pipe ends
   - Waits for both child processes to complete
   - Returns the exit status of the second command

## Key Features

- **PATH Resolution**: Automatically finds commands in system PATH directories
- **Error Handling**: Provides meaningful error messages similar to bash
- **Process Management**: Proper use of fork, exec, and waitpid
- **File Descriptor Handling**: Correct handling of stdin/stdout redirection

## Error Messages

The program provides bash-like error messages:
- File not found errors are printed to stderr
- Memory allocation failures trigger immediate exit
- Invalid command paths are reported with appropriate details

## Dependencies

- **libft**: Custom C standard library included in the project
- Standard C library (libc)

## Compilation Standards

- Compiler: cc (GCC or Clang)
- Flags: `-Wall -Wextra -Werror`
- Standards: POSIX-compliant C (unistd.h, fcntl.h, sys/types.h, sys/wait.h)

## Author

**ztoptas** - 42 Kocaeli School Project

## License

This is a student project created as part of the 42 curriculum.

## Notes

- Input file must exist and be readable
- Output file will be created if it doesn't exist, or truncated if it does
- The exit status of pipex is the exit status of the second command
- PATH environment variable is used to locate executables
