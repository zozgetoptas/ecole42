# ft_printf

A custom implementation of the standard C `printf` function in C, handling various format specifiers and output formatting.

## Overview

This project is a from-scratch recreation of the `printf` function, which is one of the most important functions in C programming. It demonstrates deep understanding of variadic functions, string processing, and type conversion.

## Features

The implementation supports the following format specifiers:

| Specifier | Description | Example |
|-----------|-------------|---------|
| `%c` | Character | `'A'` |
| `%s` | String | `"hello"` |
| `%p` | Pointer address (hexadecimal) | `0x7fff5fbff8c8` |
| `%d`, `%i` | Signed decimal integer | `-42`, `42` |
| `%u` | Unsigned decimal integer | `42` |
| `%x` | Hexadecimal (lowercase) | `2a` |
| `%X` | Hexadecimal (uppercase) | `2A` |
| `%%` | Literal percent sign | `%` |

## Project Structure

- **ft_printf.c/h**: Main printf implementation and function declarations
- **handle_*.c**: Individual handler functions for each format specifier
  - `handle_char.c` - Character handling
  - `handle_str.c` - String handling
  - `handle_number.c` - Signed integer handling
  - `handle_unsigned.c` - Unsigned integer handling
  - `handle_hexadecimal.c` - Hexadecimal conversion
  - `handle_ptr.c` - Pointer address handling
  - `handle_percent.c` - Percent sign handling
- **print_*.c**: Helper functions for number printing
  - `print_hexadecimal.c` - Hexadecimal number conversion
  - `print_unsigned_number.c` - Unsigned number conversion
- **Makefile**: Build configuration

## Compilation

To compile the project:

```bash
make
```

To clean object files:

```bash
make clean
```

To remove all generated files:

```bash
make fclean
```

To rebuild:

```bash
make re
```

## Usage

Include the header file and use the function like the standard printf:

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("Hello, %s!\n", "World");
    ft_printf("Number: %d, Hex: %x\n", 42, 42);
    ft_printf("Pointer: %p\n", (void *)&main);
    return (0);
}
```

## Return Value

Like the standard `printf`, this function returns the number of characters printed (excluding the null terminator).

## Implementation Details

The project uses:
- **Variadic arguments** (`stdarg.h`) to handle variable number of arguments
- **Format parsing** to identify and process each format specifier
- **Modular design** with separate handler functions for each format specifier
- **Helper functions** for number conversion and formatting

## Notes

- The implementation preserves the behavior of the standard `printf` function
- Proper handling of edge cases such as NULL pointers and special characters
- The project follows consistent C coding standards
