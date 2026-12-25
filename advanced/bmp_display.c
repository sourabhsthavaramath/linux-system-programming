
/**
 * @file    bmp_display.c
 * @author  Sourabh B Sthavaramath
 * @brief   BMP image display using Linux framebuffer.
 *
 * Reads a 32-bit BMP image and displays it directly
 * through the Linux framebuffer device (/dev/fb0).
 *
 * Demonstrates Linux device programming, memory
 * mapping and low-level file operations.
 *
 * System Calls:
 *     open(), read(), lseek(), ioctl(),
 *     mmap(), munmap(), close()
 *
 * Usage:
 *     ./bin/bmp_display image.bmp
 *
 * Requirements:
 *     Linux framebuffer device support.
 *     Compatible 32-bit BMP image.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <linux/fb.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <stdint.h>

/**
 * @brief Display a 32-bit BMP image using framebuffer memory.
 * @param argc Number of command-line arguments.
 * @param argv Array containing the BMP filename.
 * @return 0 on success, -1 on failure.
 */
int main(int argc, char *argv[])
{
    int fbFD, bmpFD;

    struct fb_fix_screeninfo fix_info;
    struct fb_var_screeninfo var_info;

    uint32_t *fb_ptr;
    uint32_t pixel;

    /* Validate command-line arguments */
    if (argc != 2)
    {
        printf("Usage: %s <32-bit BMP file>\n", argv[0]);
        return -1;
    }

    /* Open framebuffer device */
    fbFD = open("/dev/fb0", O_RDWR);

    if (fbFD < 0)
    {
        perror("Framebuffer open failed");
        return -1;
    }

    /* Retrieve fixed framebuffer information */
    if (ioctl(fbFD, FBIOGET_FSCREENINFO, &fix_info) < 0)
    {
        perror("FBIOGET_FSCREENINFO failed");
        close(fbFD);
        return -1;
    }

    /* Retrieve variable framebuffer information */
    if (ioctl(fbFD, FBIOGET_VSCREENINFO, &var_info) < 0)
    {
        perror("FBIOGET_VSCREENINFO failed");
        close(fbFD);
        return -1;
    }

    printf("Screen Resolution: %dx%d\n",
           var_info.xres, var_info.yres);

    printf("Bits Per Pixel  : %d\n",
           var_info.bits_per_pixel);

    /* Open BMP image file */
    bmpFD = open(argv[1], O_RDONLY);

    if (bmpFD < 0)
    {
        perror("BMP open failed");
        close(fbFD);
        return -1;
    }

    uint32_t offset, width, height;
    uint16_t bpp;

    /* Read BMP pixel data offset */
    lseek(bmpFD, 10, SEEK_SET);
    read(bmpFD, &offset, 4);

    /* Read BMP image dimensions */
    lseek(bmpFD, 18, SEEK_SET);
    read(bmpFD, &width, 4);
    read(bmpFD, &height, 4);

    /* Read BMP bits per pixel */
    lseek(bmpFD, 28, SEEK_SET);
    read(bmpFD, &bpp, 2);

    printf("BMP Resolution: %dx%d\n", width, height);
    printf("BMP BPP       : %d\n", bpp);

    /* Validate supported BMP bit depth */
    if (bpp != 32)
    {
        printf("Error: Only 32-bit BMP supported\n");
        close(fbFD);
        close(bmpFD);
        return -1;
    }

    /* Validate image dimensions against screen resolution */
    if (width > var_info.xres || height > var_info.yres)
    {
        printf("Error: BMP size exceeds screen resolution\n");
        close(fbFD);
        close(bmpFD);
        return -1;
    }

    /* Calculate framebuffer memory size */
    long screensize = fix_info.line_length * var_info.yres;

    /* Map framebuffer memory into the process address space */
    fb_ptr = (uint32_t *)mmap(NULL,
                             screensize,
                             PROT_READ | PROT_WRITE,
                             MAP_SHARED,
                             fbFD,
                             0);

    if (fb_ptr == MAP_FAILED)
    {
        perror("mmap failed");
        close(fbFD);
        close(bmpFD);
        return -1;
    }

    /* Move to the BMP pixel data */
    lseek(bmpFD, offset, SEEK_SET);

    int line_length = fix_info.line_length / 4;

    /* Copy bottom-up BMP pixel data into framebuffer */
    for (int i = height - 1; i >= 0; i--)
    {
        for (int j = 0; j < width; j++)
        {
            read(bmpFD, &pixel, 4);
            fb_ptr[i * line_length + j] = pixel;
        }
    }

    printf("Image displayed successfully!\n");

    /* Release mapped memory and file descriptors */
    munmap(fb_ptr, screensize);
    close(bmpFD);
    close(fbFD);

    return 0;
}
