
/**
 * @file    my_tail.c
 * @author  Sourabh B Sthavaramath
 * @brief   Implementation of a basic Linux tail utility.
 *
 * Uses a two-pass file reading approach to display
 * the last 10 lines of a file.
 *
 * System Calls:
 *     open(), read(), write(), close()
 *
 * Usage:
 *     ./bin/my_tail file.txt
 */

#include <unistd.h>   // read(), write(), close()
#include <fcntl.h>    // open()
#include <stdio.h>    // perror()
#include <stdlib.h>   // exit()

/**
 * @brief Read and display the ending portion of a file.
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line arguments.
 * @return Program exit status.
 */
int main(int argc, char *argv[])
{
    int fd, ret, total_lines = 0, current = 0;
    char ch;

    /* Validate command-line arguments */
    if (argc < 2)
    {
        write(2, "Usage: ./my_tail <file>\n", 25);
        exit(EXIT_FAILURE);
    }

    /* Open file in read-only mode */
    fd = open(argv[1], O_RDONLY);

    if (fd < 0)
    {
        perror("open");
        exit(EXIT_FAILURE);
    }

    /* First pass: count total newline characters */
    while ((ret = read(fd, &ch, 1)) > 0)
    {
        if (ch == '\n')
            total_lines++;
    }

    close(fd);

    /* Calculate the starting line threshold */
    int target = total_lines - 10;

    if (target < 0)
        target = 0;

    /* Reopen the file for the second pass */
    fd = open(argv[1], O_RDONLY);

    /* Display content after reaching the target threshold */
    while ((ret = read(fd, &ch, 1)) > 0)
    {
        if (ch == '\n')
            current++;

        if (current >= target)
            write(1, &ch, 1);
    }

    /* Release the file descriptor */
    close(fd);

    return 0;
}
