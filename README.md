*This project has been created as part of the 42 curriculum by rbagheri.*

## Description

**get_next_line** is a C function that reads and returns one line at a time from a file descriptor. Each successive call returns the next line until there is nothing left to read, at which point it returns `NULL`. The function works with any file descriptor — regular files, standard input, etc.

The key concept introduced by this project is **static variables**: a variable that retains its value between function calls, allowing the function to remember where it left off between successive reads.

## Instructions

### Compilation

The project uses a configurable buffer size set at compile time via `-D BUFFER_SIZE=n`. A default value of 42 is used if not specified.

```bash
# Compile with default buffer size
make

# Compile manually with a custom buffer size
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

### Makefile rules

| Rule     | Description                        |
|----------|------------------------------------|
| `all`    | Builds `get_next_line.a`           |
| `bonus`  | Builds with multi-fd bonus support |
| `clean`  | Removes object files               |
| `fclean` | Removes object files and archive   |
| `re`     | Rebuilds from scratch              |

### Usage example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("file.txt", O_RDONLY);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

## Algorithm

The function uses a **static stash** strategy:

1. **Stash**: A `static char *stash` persists between calls and holds any leftover data read beyond the last newline.
2. **Read loop**: On each call, data is read in chunks of `BUFFER_SIZE` bytes and appended to the stash via `ft_strjoin`, until a newline character (`\n`) is found in the stash or EOF is reached.
3. **Extract line**: Once a newline is in the stash (or EOF), the portion up to and including `\n` is extracted as the return value using `ft_substr`.
4. **Update stash**: The remainder after the newline is kept in the stash for the next call. If nothing remains, the stash is freed and set to `NULL`.

This approach reads as little as possible per call and never loads the entire file at once.

**Why static?** A local variable would be lost between calls. A global variable is forbidden by the project rules. A `static` variable inside the function persists across calls without polluting the global scope — the perfect fit.

**Bonus variant**: The bonus uses `static char *stash[MAX_FD]` — an array indexed by file descriptor — so each fd has its own independent stash, allowing interleaved reads from multiple file descriptors with a single static variable.

## Resources

- [C Static Variables — cppreference](https://en.cppreference.com/w/c/language/storage_duration)
- [read(2) man page](https://man7.org/linux/man-pages/man2/read.2.html)
- [malloc(3) / free(3) man page](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [File Descriptors — Wikipedia](https://en.wikipedia.org/wiki/File_descriptor)

### AI usage

AI was not used to write or generate any part of this project. It was only consulted to get explanations of concepts and functions encountered during development.
