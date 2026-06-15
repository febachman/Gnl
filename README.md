*This project has been created as part of the 42 curriculum by <fbachman>*

# get_next_line()

## Description
This project centers on implementing a function that reads a file line by line, returning a single line with each consecutive call. At its core, this assignment serves as a practical deep dive into **static variables** in C, and reinforces the knowledge of memory management, string manipulation and file reading.

## Overview
The primary objective of **Get Next Line** is to code a function that reads a single line from a file descriptor, ending with a newline character (`\n`) or EOF, each time it is called.
The functions works as expected both when reading a ile and when reading from the standard input.

This project introduces foundational systems-level concepts in C programming:

• **Static variables** and their persistence in memory across function lifecycles.

• **Dynamic memory allocation** (`malloc`, `free`) paired with strict memory leak prevention and edge-case management.

• High-performance I/O operations using a dynamic, compile-time configurable buffer size (`BUFFER_SIZE`).

### Bonus Implementation
This repository features the bonus implementation that meets the following constraints:

•  **Single Static Variable:** All persistent states across execution lifecycles are managed using exactly *one* static variable.

•  **Multiple File Descriptors:** The function can handle concurrent interleaved reading from multiple files. For instance, you can safely fetch a line from `fd 3`, switch to `fd 4`, call `fd 5`, and then return back to `fd 3` without losing track of the respective pointers, messing up reading positions, or leaking cross-contamination data.

## Algorithm & Data Structure Justification

The core challenge is handling situations where the read() call fetches more data than a single line.


• **The Static Variable:** Functions as a persistent cache. By retaining its data across multiple function calls, it "remembers" the leftover text from a previous read, acting as the starting point for the next line.


• **Storage Choice:** A contiguous heap-allocated string buffer ensures $O(1)$ sequential access when scanning for the newline character (\n), minimizing character-processing overhead.

The core challenge is handling situations where the `read()` call fetches more data than a single line.

• **The Static Variable:** Functions as a persistent cache. By retaining its data across multiple function calls, it "remembers" the leftover text from a previous read, acting as the starting point for the next line.

• **Storage Choice:** A contiguous heap-allocated string buffer ensures $O(1)$ sequential access when scanning for the newline character (\n), minimizing character-processing overhead.

• **Storage Choice - Bonus:** A dynamically allocated linked list (`t_fd_list`) where each node contains a contiguous heap-allocated string buffer (`stash`). This structure ensures that memory scales dynamically ($O(N)$ where $N$ is the number of active open files) instead of wasting a fixed, large static array segment. The underlying contiguous string buffer ensures $O(1)$ sequential access when scanning for the newline character (`\n`), minimizing character-processing overhead.

### Step-by-Step Logic

1-  **Retrieval (`ft_get_node`):** The function searches the static linked list for a node matching the current `fd`. If found, it is reused; if not, a new node is dynamically allocated and pushed to the front.

2-  **Buffering (`ft_read_to_stash`):** The function reads chunks of `BUFFER_SIZE` into a temporary buffer and joins them with the node's existing `stash` string until a newline (`\n`) is found or EOF is reached.

3-  **Extraction (`ft_extract_line`):** Once a boundary is located, the line up to `\n` is extracted to be returned. The remaining characters after the newline are re-saved into the node's `stash` pointer.

4-  **Node Deletion (`ft_remove`):** If an `fd` reaches EOF or encounters a reading error, its node is completely freed and removed from the list to prevent memory leaks and dangling pointers.

## Instructions

### Compilation & Installation

### Repository Structure

The project is split into standard mandatory and bonus files:
* `get_next_line.c` / `get_next_line_utils.c` / `get_next_line.h` (Mandatory)
* `get_next_line_bonus.c` / `get_next_line_utils_bonus.c` / `get_next_line_bonus.h` (Bonus)

### Compilation
To compile the library alongside the evaluation/test source main file, it must pass the compiler the `-D BUFFER_SIZE=X` flag to specify the buffer threshold.

**To compile the Mandatory parts:**
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

**To compile the Bonus parts:**
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main_bonus.c -o gnl_bonus
```
### Usage & Examples
To use `get_next_line` in your code, include the header and compile your source files alongside the GNL implementation. Below is a practical example of how to test the function with multiple files concurrently (bonus capability).

#### Example Code (`main.c`)

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(int ac, char **av)
{
    int     fd;
    char    *line;
    int     line_count;

    if (ac != 2)
    {
        printf("Usage: %s <filename>\n", av[0]);
        return (1);
    }
    fd = open(av[1], O_RDONLY);
    if (fd < 0)
    {
        perror("Error on opening file");
        return (1);
    }
    printf("--- READING FILE: %s ---\n", av[1]);
    line_count = 1;
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("Line %02d: %s\n", line_count++, line);
        free(line);
    }
    close(fd);
    printf("--- END OF FILE ---\n");
    return (0);
}
```

Compilation Command

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o gnl_test
```

Sample target file

```bash
echo -e "Hello from the first line!\nHey, this is line two\nSuccess, you've reached the end!" > test.txt
```

Runing the executable
```bash
./gnl_test test.txt
```

Expected Output

--- READING FILE: test.txt ---

Line 01: Hello from the first line!


Line 02: Hey, this is line two


Line 03: Success, you've reached the end!


--- END OF FILE ---

## Resources

### References
• [Acelera Notion] - (https://rodsmade.notion.site/Acelera-Get_next_line-4902aab835ef4b86a7c55d82cc5c19ec)

• [Geeks for Geeks] - Read Command - (https://www.geeksforgeeks.org/linux-unix/read-command-in-linux-with-examples/)

• [Geeks for Geeks] - Static Variables - (https://www.geeksforgeeks.org/c/static-variables-in-c/)

### AI Usage
• **Bug Detection & Edge-Case Brainstorming:** Assisted in identifying potential memory leaks and edge cases.

• **Architecture Validation:** Used to validate the conceptual logic of managing multiple file descriptors using a single static pointer to a linked list structure.

• **Documentation & Technical Writing:** Assisted in structuring, formatting, and refining this `README.md` file, ensuring clear technical prose and a professional presentation.
