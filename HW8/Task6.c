#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>

int main(void) {
    const char *filename = "numbers.txt";

    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open create");
        return EXIT_FAILURE;
    }

    for (int i = 1; i <= 10; i++) {
        char line[16];
        int len = snprintf(line, sizeof(line), "%d\n", i);
        if (write(fd, line, (size_t)len) != len) {
            perror("write initial numbers");
            close(fd);
            return EXIT_FAILURE;
        }
    }
    close(fd);

    fd = open(filename, O_RDWR);
    if (fd == -1) {
        perror("open O_RDWR");
        return EXIT_FAILURE;
    }

    off_t line4_offset = -1;
    off_t line5_offset = -1;
    off_t current_pos = 0;
    int newline_count = 0;
    char ch;

    while (read(fd, &ch, 1) == 1) {
        current_pos++;
        if (ch == '\n') {
            newline_count++;
            if (newline_count == 3) {
                line4_offset = current_pos; 
            } else if (newline_count == 4) {
                line5_offset = current_pos; 
                break;
            }
        }
    }

    if (line4_offset == -1 || line5_offset == -1) {
        fprintf(stderr, "Could not locate line 4 boundaries\n");
        close(fd);
        return EXIT_FAILURE;
    }

    off_t file_end = lseek(fd, 0, SEEK_END);
    size_t remainder_size = (size_t)(file_end - line5_offset);
    char *remainder = malloc(remainder_size);
    if (remainder == NULL) {
        perror("malloc");
        close(fd);
        return EXIT_FAILURE;
    }

    if (lseek(fd, line5_offset, SEEK_SET) == -1) {
        perror("lseek line 5");
        free(remainder);
        close(fd);
        return EXIT_FAILURE;
    }

    if (read(fd, remainder, remainder_size) != (ssize_t)remainder_size) {
        perror("read remainder");
        free(remainder);
        close(fd);
        return EXIT_FAILURE;
    }

    if (lseek(fd, line4_offset, SEEK_SET) == -1) {
        perror("lseek line 4");
        free(remainder);
        close(fd);
        return EXIT_FAILURE;
    }

    const char *replacement = "100\n";
    if (write(fd, replacement, strlen(replacement)) != (ssize_t)strlen(replacement)) {
        perror("write replacement");
        free(remainder);
        close(fd);
        return EXIT_FAILURE;
    }

    if (write(fd, remainder, remainder_size) != (ssize_t)remainder_size) {
        perror("write remainder");
        free(remainder);
        close(fd);
        return EXIT_FAILURE;
    }
    free(remainder);

    if (lseek(fd, 0, SEEK_SET) == -1) {
        perror("lseek rewind");
        close(fd);
        return EXIT_FAILURE;
    }

    char buf[256];
    ssize_t n;
    printf("Final file contents:\n");
    while ((n = read(fd, buf, sizeof(buf))) > 0) {
        if (write(STDOUT_FILENO, buf, (size_t)n) != n) {
            perror("write stdout");
            close(fd);
            return EXIT_FAILURE;
        }
    }

    close(fd);
    return EXIT_SUCCESS;
}