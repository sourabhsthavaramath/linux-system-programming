
/**
 * @file    wc.c
 * @author  Sourabh B Sthavaramath
 * @brief   Implementation of a basic Linux wc utility.
 *
 * Counts lines, words and bytes in a file using
 * low-level Linux file operations.
 *
 * System Calls:
 *     open(), read(), write(), close()
 *
 * Supported Options:
 *     -l : Line count
 *     -w : Word count
 *     -c : Byte count
 *
 * Usage:
 *     ./bin/wc file.txt
 *     ./bin/wc -l file.txt
 *     ./bin/wc -w file.txt
 *     ./bin/wc -c file.txt
 */

#include <unistd.h>   // read(), write(), close()
#include <fcntl.h>    // open()
#include <stdio.h>    // printf(), perror()
#include <stdlib.h>
#include <string.h>   // strcmp()

/**
 * @brief Count lines, words and bytes in an input file.
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line arguments.
 * @return Program exit status.
 */
int main(int argc, char *argv[])
{
    int fd, ret;
    char ch;

    /* File content counters */
    int lines = 0, words = 0, chars = 0;
    int in_word = 0;

    /* Command-line option flags */
    int flag_l = 0, flag_w = 0, flag_c = 0;
    char *filename = NULL;

    /* Validate command-line arguments */
    if (argc < 2)
    {
        write(2, "Usage: wc [-lwc] file\n", 22);
        return 1;
    }

    /* Parse command-line options */
    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-l") == 0)
            flag_l = 1;
        else if (strcmp(argv[i], "-w") == 0)
            flag_w = 1;
        else if (strcmp(argv[i], "-c") == 0)
            flag_c = 1;
        else
            filename = argv[i];
    }

    /* Verify that a filename was supplied */
    if (!filename)
    {
        write(2, "File missing\n", 13);
        return 1;
    }

    /* Enable all counters when no option is specified */
    if (!flag_l && !flag_w && !flag_c)
        flag_l = flag_w = flag_c = 1;

    /* Open file in read-only mode */
    fd = open(filename, O_RDONLY);

    if (fd < 0)
    {
        perror("open");
        return 1;
    }

    /* Read and process file contents */
    while ((ret = read(fd, &ch, 1)) > 0)
    {
        /* Count bytes */
        chars++;

        /* Count newline characters */
        if (ch == '\n')
            lines++;

        /* Detect word boundaries */
        if (ch == ' ' || ch == '\n' || ch == '\t')
            in_word = 0;
        else if (!in_word)
        {
            words++;
            in_word = 1;
        }
    }

    /* Release the file descriptor */
    close(fd);

    /* Display requested counters */
    if (flag_l)
        printf("%d ", lines);

    if (flag_w)
        printf("%d ", words);

    if (flag_c)
        printf("%d ", chars);

    printf("%s\n", filename);

    return 0;
}
