#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define CHUNK_SIZE 4096

static void strip_newline(char *s) {
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n') {
        s[len - 1] = '\0';
    }
}

static ssize_t read_chunk(int fd, unsigned char *buf, size_t max_len) {
    size_t total = 0;
    while (total < max_len) {
        ssize_t r = read(fd, buf + total, max_len - total);
        if (r == -1) {
            if (errno == EINTR) continue;
            return -1;
        }
        if (r == 0) break; 
        total += (size_t)r;
    }
    return (ssize_t)total;
}

int main(void) {
    char path1[512];
    char path2[512];

    printf("Enter first file path: ");
    if (fgets(path1, sizeof(path1), stdin) == NULL) return EXIT_FAILURE;
    strip_newline(path1);

    printf("Enter second file path: ");
    if (fgets(path2, sizeof(path2), stdin) == NULL) return EXIT_FAILURE;
    strip_newline(path2);

    int fd1 = open(path1, O_RDONLY);
    if (fd1 == -1) {
        perror("open first file");
        return EXIT_FAILURE;
    }

    int fd2 = open(path2, O_RDONLY);
    if (fd2 == -1) {
        perror("open second file");
        close(fd1);
        return EXIT_FAILURE;
    }

    unsigned char buf1[CHUNK_SIZE];
    unsigned char buf2[CHUNK_SIZE];
    size_t byte_index = 0;

    while (1) {
        ssize_t n1 = read_chunk(fd1, buf1, CHUNK_SIZE);
        ssize_t n2 = read_chunk(fd2, buf2, CHUNK_SIZE);

        if (n1 == -1 || n2 == -1) {
            perror("read");
            close(fd1);
            close(fd2);
            return EXIT_FAILURE;
        }

        ssize_t min_n = (n1 < n2) ? n1 : n2;

        for (ssize_t i = 0; i < min_n; i++) {
            if (buf1[i] != buf2[i]) {
                printf("Files differ at byte %zu\n", byte_index + (size_t)i);
                close(fd1);
                close(fd2);
                return EXIT_FAILURE;
            }
        }

        byte_index += (size_t)min_n;
        if (n1 != n2) {
            printf("Files differ at byte %zu\n", byte_index);
            close(fd1);
            close(fd2);
            return EXIT_FAILURE;
        }
        if (n1 == 0 && n2 == 0) {
            break;
        }
    }

    printf("Files are identical\n");
    close(fd1);
    close(fd2);
    return EXIT_SUCCESS;
}