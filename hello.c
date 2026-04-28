/*
 * Userspace program that communicates with the vga_ball device driver
 * through ioctls and tests fixed positions
 */

#include <stdio.h>
#include "vga_ball.h"
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int vga_ball_fd;

void set_position(unsigned short x, unsigned short y)
{
    vga_ball_arg_t vla;
    vla.pos.x = x;
    vla.pos.y = y;

    if (ioctl(vga_ball_fd, VGA_BALL_WRITE_POSITION, &vla)) {
        perror("ioctl(VGA_BALL_WRITE_POSITION) failed");
    }
}

int main(void)
{
    static const char filename[] = "/dev/vga_ball";

    printf("VGA ball manual position test\n");

    if ((vga_ball_fd = open(filename, O_RDWR)) == -1) {
        fprintf(stderr, "could not open %s\n", filename);
        return -1;
    }

    set_position(100, 100);
    sleep(1);

    set_position(500, 100);
    sleep(1);

    set_position(500, 300);
    sleep(1);

    set_position(100, 300);
    sleep(1);

    set_position(320, 240);
    sleep(1);

    return 0;
}