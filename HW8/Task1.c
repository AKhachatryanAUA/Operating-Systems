#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define BUF_SIZE 4096

static void strip_newline(char *s) {
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n') {
        s[len - 1] = '\0';
    }
}

int main(void) {
    char src_path[512];
    char dst_path[512];

    printf("Enter source file path: ");
    if (fgets(src_path, sizeof(src_path), stdin) == NULL) {
        fprintf(stderr, "Failed to read source path\n");
        return EXIT_FAILURE;
    }
    strip_newline(src_path);

    printf("Enter destination file path: ");
    if (fgets(dst_path, sizeof(dst_path), stdin) == NULL) {
        fprintf(stderr, "Failed to read destination path\n");
        return EXIT_FAILURE;
    }
    strip_newline(dst_path);

    int src_fd = open(src_path, O_RDONLY);
    if (src_fd == -1) {
        perror("open source");
        return EXIT_FAILURE;
    }

    int dst_fd = open(dst_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dst_fd == -1) {
        perror("open destination");
        close(src_fd);
        return EXIT_FAILURE;
    }

    char buf[BUF_SIZE];
    ssize_t bytes_read;
    size_t total_copied = 0;

    while ((bytes_read = read(src_fd, buf, sizeof(buf))) != 0) {
        if (bytes_read == -1) {
            if (errno == EINTR) continue;
            perror("read");
            close(src_fd);
            close(dst_fd);
            return EXIT_FAILURE;
        }

        ssize_t total_written = 0;
        while (total_written < bytes_read) {
            ssize_t written = write(dst_fd, buf + total_written, bytes_read - total_written);
            if (written == -1) {
                if (errno == EINTR) continue;
                perror("write");
                close(src_fd);
                close(dst_fd);
                return EXIT_FAILURE;
            }
            total_written += written;
        }
        total_copied += (size_t)bytes_read;
    }

    if (close(src_fd) == -1) perror("close source");
    if (close(dst_fd) == -1) perror("close destination");

    printf("Total bytes copied: %zu\n", total_copied);
    return EXIT_SUCCESS;
}