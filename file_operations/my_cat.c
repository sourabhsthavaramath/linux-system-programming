
/**
 * @file    my_cat.c
 * @author  Sourabh B Sthavaramath
 * @brief   Implementation of a basic Linux cat utility.
 *
 * Displays the contents of one or more files using
 * low-level Linux system calls and buffered file reading.
 *
 * System Calls:
 *     open(), read(), write(), close()
 *
 * Usage:
 *     ./bin/my_cat file1 [file2 ...]
 */

#include <unistd.h>   // read(), write(), close()
#include <fcntl.h>    // open()
#include <stdio.h>    // perror()
#include <stdlib.h>   // exit()

#define BUF_SIZE 1024

/**
 * @brief Read input files and display their contents.
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line arguments.
 * @return Program exit status.
 */
int main(int argc, char *argv[])
{
    int fd, ret, i;
    char buffer[BUF_SIZE];

    /* Validate command-line arguments */
    if (argc < 2)
    {
        write(2, "Usage: ./my_cat <file1> [file2 ...]\n", 37);
        exit(EXIT_FAILURE);
    }

    /* Process each input file */
    for (i = 1; i < argc; i++)
    {
        /* Open file in read-only mode */
        fd = open(argv[i], O_RDONLY);

        if (fd < 0)
        {
            perror("open");
            continue;
        }

        /* Read file in chunks and write to standard output */
        while ((ret = read(fd, buffer, BUF_SIZE)) > 0)
        {
            if (write(1, buffer, ret) != ret)
            {
                perror("write");
                close(fd);
                exit(EXIT_FAILURE);
            }
        }

        /* Check for file read errors */
        if (ret < 0)
        {
            perror("read");
        }

        /* Release the file descriptor */
        close(fd);
    }

    return 0;
}
