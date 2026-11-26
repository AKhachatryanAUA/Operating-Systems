#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>

int main(void) {
    const char *filename = "sparse.bin";

    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open for write");
        return EXIT_FAILURE;
    }

    if (write(fd, "START", 5) != 5) {
        perror("write START");
        close(fd);
        return EXIT_FAILURE;
    }

    if (lseek(fd, 1024 * 1024, SEEK_CUR) == -1) {
        perror("lseek");
        close(fd);
        return EXIT_FAILURE;
    }

    if (write(fd, "END", 3) != 3) {
        perror("write END");
        close(fd);
        return EXIT_FAILURE;
    }

    if (close(fd) == -1) {
        perror("close");
        return EXIT_FAILURE;
    }

    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("open for read");
        return EXIT_FAILURE;
    }

    off_t apparent_size = lseek(fd, 0, SEEK_END);
    if (apparent_size == -1) {
        perror("lseek SEEK_END");
        close(fd);
        return EXIT_FAILURE;
    }

    /*
     * Why disk usage (du) is much smaller than apparent size:
     * Modern filesystems (ext4, XFS, Btrfs, APFS) support sparse files. Instead of
     * allocating physical disk blocks for the 1 MiB unwritten gap ("hole"), the
     * filesystem only records metadata noting the empty range. Physical disk blocks
     * are only allocated for the blocks actually containing "START" and "END",
     * while reads from the hole return zero bytes dynamically.
     */
    printf("Apparent file size: %lld bytes\n", (long long)apparent_size);

    close(fd);
    return EXIT_SUCCESS;
}