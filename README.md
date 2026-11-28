*This project has been created as part of the 42 curriculum by imel-hac.*
## Description

**get_next_line** is a C function that reads a file descriptor one line at a
time. Each call to `get_next_line(fd)` returns the next line, including its
terminating `\n` when there is one. It returns `NULL` when there is nothing
left to read or when an error occurs.

The goal is to learn how to read from a file descriptor in controlled chunks,
and how to manage dynamic memory and static variables in C without leaks.
The function works with any `BUFFER_SIZE` set at compile time
(`-D BUFFER_SIZE=n`), and with files, standard input, and other descriptors.

### Overview

Each call reads `BUFFER_SIZE` bytes at a time with `read` and appends them to
a static *stash*, until the stash contains a newline or the end of the file
is reached. The function then extracts the first line from the stash and
returns it. The remaining characters stay in the stash for the next call, so
no data is lost between calls.

The project uses only `read`, `malloc` and `free`. A small set of helpers
handles string length, duplication, joining and safe freeing.

### Bonus

The bonus version keeps one stash per file descriptor, so several descriptors
can be read alternately without losing or mixing their data. It is built from
`get_next_line_bonus.c`, `get_next_line_utils_bonus.c` and
`get_next_line_bonus.h`.
## Instructions
### Compilation

The function is not a standalone program. Compile its source files together with your own `main.c`. `BUFFER_SIZE` is set at compile time with `-D`. If you omit it, the default value of 4096 from the header is used.

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -D BUFFER_SIZE=42
```

To compile the bonus version (multiple file descriptors):

```bash
cc -Wall -Wextra -Werror get_next_line_bonus.c get_next_line_utils_bonus.c main.c -D BUFFER_SIZE=42
```

Without `-o`, the executable is named `a.out`, so run it with `./a.out`.
### Installation

**Requirements:** a C compiler (`cc`, `gcc` or `clang`) on Linux or macOS. `valgrind` is optional, for checking memory leaks.

Clone the repository and move into it:

```bash
git clone <repository_url> get_next_line
cd get_next_line
```

The project contains these files:

```
get_next_line.c
get_next_line_utils.c
get_next_line.h
get_next_line_bonus.c          # bonus
get_next_line_utils_bonus.c    # bonus
get_next_line_bonus.h          # bonus
```
### Execution

The `main.c` below first creates `test.txt` with `write`, then reads it back line by line with `get_next_line`:

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"

int	main(void)
{
	int			fd;
	char		*line;
	const char	*text;

	text = "Hello 42\nget_next_line\n\nlast line without newline";
	fd = open("test.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
		return (1);
	if (write(fd, text, ft_strlen(text)) < 0)
    {
        close(fd);
		return (1);
    }
	close(fd);
	fd = open("test.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

Compile and run it:

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -D BUFFER_SIZE=42
./a.out
```

Expected output (the last line has no `\n`, so `get_next_line` returns it without one):

```
Hello 42
get_next_line

last line without newline
```

To check for memory leaks and errors:

```bash
valgrind --leak-check=full ./a.out
```

To test different buffer sizes, recompile with another `BUFFER_SIZE` and run again:

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -D BUFFER_SIZE=1
./a.out

cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -D BUFFER_SIZE=10000000
./a.out
```
## Resources

### Documentation

- [`read(2)`](https://man7.org/linux/man-pages/man2/read.2.html): reading from a file descriptor, return values and errors.
- [`open(2)`](https://man7.org/linux/man-pages/man2/open.2.html) and [`close(2)`](https://man7.org/linux/man-pages/man2/close.2.html): opening and closing file descriptors.
- [`write(2)`](https://man7.org/linux/man-pages/man2/write.2.html): writing to a file descriptor.
- [`malloc(3)` / `free(3)`](https://man7.org/linux/man-pages/man3/malloc.3.html): dynamic memory allocation.
### Use of AI

I used AI (Claude) as a learning assistant to help me understand the concepts behind the project, not to write the code.

It helped me with:

- **File descriptors:** understanding what they are, how `open`, `read` and `close` work together, and what `read` returns (bytes read, `0` at end of file, `-1` on error).
- **Static variables:** understanding why a `static` variable keeps its value between calls, and how that lets `get_next_line` remember the leftover data after each line.
- **Buffer and `BUFFER_SIZE`:** understanding how reading in chunks works, and why the function must work with any buffer size.
- **Memory management:** understanding when to `malloc` and `free`, how to avoid leaks, and how to read `valgrind` output.
- **Bonus:** understanding how to keep one stash per file descriptor to read several files alternately.

The code in `get_next_line.c`, `get_next_line_utils.c` and their bonus versions was written, tested and debugged by me. I made sure I understood every concept and explanation before applying it.
## Features

- Reads a file descriptor **one line at a time**, including the terminating `\n` when there is one.
- Works with regular files, standard input, pipes and any other readable descriptor.
- Works with **any `BUFFER_SIZE`**, set at compile time with `-D BUFFER_SIZE=n` (default: 4096).
- Handles the last line without a trailing `\n`, empty lines and empty files.
- Returns `NULL` at end of file and on errors (invalid fd, `read` failure, allocation failure), with no memory leaks.
- Uses only `read`, `malloc` and `free`.
- **Bonus:** handles several file descriptors at the same time, without mixing their data.

## Usage examples

### Reading a file line by line

```c
int		fd;
char	*line;

fd = open("test.txt", O_RDONLY);
line = get_next_line(fd);
while (line)
{
	printf("%s", line);
	free(line);
	line = get_next_line(fd);
}
close(fd);
```

The caller owns each returned line and must `free` it.

### Reading from standard input

```c
char	*line;

line = get_next_line(0);
```

### Bonus: reading two files alternately

```c
int		fd1;
int		fd2;
char	*line;

fd1 = open("file1.txt", O_RDONLY);
fd2 = open("file2.txt", O_RDONLY);
line = get_next_line(fd1);   // first line of file1.txt
free(line);
line = get_next_line(fd2);   // first line of file2.txt
free(line);
line = get_next_line(fd1);   // second line of file1.txt
free(line);
close(fd1);
close(fd2);
```

## Technical choices

- **No libft:** the subject does not allow it for this project, so the helpers `ft_strlen`, `ft_strdup` and `ft_strjoin` are reimplemented in `get_next_line_utils.c`.
- **Default `BUFFER_SIZE`:** the header defines 4096 with `#ifndef`, so the program still compiles without `-D BUFFER_SIZE`, and the `-D` value takes priority when given.
- **`ft_free` helper:** it frees a pointer and sets it to `NULL`, which prevents double frees and dangling pointers in the error paths.
- **Static stash:** it keeps leftover data between calls without a global variable (see the Algorithm section for the full justification).
- **Bonus array size:** `MAX_FD` is set to 1024 by default and can be overridden at compile time with `-D MAX_FD=n`.
- **Compilation flags:** the code compiles with `-Wall -Wextra -Werror` and follows the 42 Norm.