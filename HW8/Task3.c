#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>

int main(void) {
    char path[512];
    printf("Enter path to an existing text file: ");
    if (fgets(path, sizeof(path), stdin) == NULL) {
        fprintf(stderr, "Failed to read path\n");
        return EXIT_FAILURE;
    }
    size_t len = strlen(path);
    if (len > 0 && path[len - 1] == '\n') {
        path[len - 1] = '\0';
    }

    int fd = open(path, O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    off_t size = lseek(fd, 0, SEEK_END);
    if (size == -1) {
        perror("lseek");
        close(fd);
        return EXIT_FAILURE;
    }

    char ch;
    for (off_t pos = size - 1; pos >= 0; pos--) {
        if (lseek(fd, pos, SEEK_SET) == -1) {
            perror("lseek backward");
            close(fd);
            return EXIT_FAILURE;
        }
        if (read(fd, &ch, 1) != 1) {
            perror("read");
            close(fd);
            return EXIT_FAILURE;
        }
        if (write(STDOUT_FILENO, &ch, 1) != 1) {
            perror("write stdout");
            close(fd);
            return EXIT_FAILURE;
        }
    }

    char nl = '\n';
    if (write(STDOUT_FILENO, &nl, 1) != 1) {
        perror("write newline");
        close(fd);
        return EXIT_FAILURE;
    }

    close(fd);
    return EXIT_SUCCESS;
}