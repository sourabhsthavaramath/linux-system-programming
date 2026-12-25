
/**
 * @file    my_head.c
 * @author  Sourabh B Sthavaramath
 * @brief   Implementation of a basic Linux head utility.
 *
 * Displays the first 10 lines of a file using
 * low-level Linux system calls.
 *
 * System Calls:
 *     open(), read(), write(), close()
 *
 * Usage:
 *     ./bin/my_head file.txt
 */

#include <unistd.h>   // read(), write(), close()
#include <fcntl.h>    // open()
#include <stdio.h>    // perror()
#include <stdlib.h>   // exit()

/**
 * @brief Display the first 10 lines of a file.
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line arguments.
 * @return Program exit status.
 */
int main(int argc, char *argv[])
{
    int fd, ret, lines = 0;
    char ch;

    /* Validate command-line arguments */
    if (argc < 2)
    {
        write(2, "Usage: ./my_head <file>\n", 25);
        exit(EXIT_FAILURE);
    }

    /* Open file in read-only mode */
    fd = open(argv[1], O_RDONLY);

    if (fd < 0)
    {
        perror("open");
        exit(EXIT_FAILURE);
    }

    /* Read characters until 10 lines have been displayed */
    while ((ret = read(fd, &ch, 1)) > 0 && lines < 10)
    {
        write(1, &ch, 1);

        /* Count newline characters */
        if (ch == '\n')
            lines++;
    }

    /* Release the file descriptor */
    close(fd);

    return 0;
}
