#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>

int main(void) {
    const char *filename = "data.txt";
    const char *alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open for write");
        return EXIT_FAILURE;
    }

    if (write(fd, alphabet, 26) != 26) {
        perror("write");
        close(fd);
        return EXIT_FAILURE;
    }

    if (close(fd) == -1) {
        perror("close");
        return EXIT_FAILURE;
    }

    fd = open(filename, O_RDWR);
    if (fd == -1) {
        perror("open O_RDWR");
        return EXIT_FAILURE;
    }

    off_t size = lseek(fd, 0, SEEK_END);
    if (size == -1) {
        perror("lseek initial size");
        close(fd);
        return EXIT_FAILURE;
    }
    printf("Initial size: %lld bytes\n", (long long)size);

    if (ftruncate(fd, 10) == -1) {
        perror("ftruncate");
        close(fd);
        return EXIT_FAILURE;
    }

    size = lseek(fd, 0, SEEK_END);
    if (size == -1) {
        perror("lseek new size");
        close(fd);
        return EXIT_FAILURE;
    }
    printf("New size after truncation: %lld bytes\n", (long long)size);

    if (lseek(fd, 0, SEEK_SET) == -1) {
        perror("lseek rewind");
        close(fd);
        return EXIT_FAILURE;
    }

    char buf[64];
    ssize_t n = read(fd, buf, sizeof(buf) - 1);
    if (n == -1) {
        perror("read");
        close(fd);
        return EXIT_FAILURE;
    }
    buf[n] = '\0';

    printf("Remaining content: %s\n", buf);

    close(fd);
    return EXIT_SUCCESS;
}