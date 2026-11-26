#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <errno.h>

int main(void) {
    int fd = open("log.txt", O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd == -1) {
        perror("open log.txt");
        return EXIT_FAILURE;
    }

    char input[512];
    ssize_t bytes_read = 0;
    char ch;

    while (bytes_read < (ssize_t)(sizeof(input) - 1)) {
        ssize_t r = read(STDIN_FILENO, &ch, 1);
        if (r == -1) {
            if (errno == EINTR) continue;
            perror("read stdin");
            close(fd);
            return EXIT_FAILURE;
        }
        if (r == 0) break; // EOF
        input[bytes_read++] = ch;
        if (ch == '\n') break;
    }
    input[bytes_read] = '\0';

    char log_entry[600];
    int entry_len;
    if (bytes_read > 0 && input[bytes_read - 1] == '\n') {
        entry_len = snprintf(log_entry, sizeof(log_entry), "PID=%d: %s", (int)getpid(), input);
    } else {
        entry_len = snprintf(log_entry, sizeof(log_entry), "PID=%d: %s\n", (int)getpid(), input);
    }

    if (write(fd, log_entry, (size_t)entry_len) != entry_len) {
        perror("write log");
        close(fd);
        return EXIT_FAILURE;
    }

    /*
     * Why SEEK_CUR returns a growing offset even with O_APPEND:
     * When a file is opened with O_APPEND, the kernel atomically moves the open
     * file description's current file offset to the end of the file immediately
     * before each write() operation, and then advances that offset by the exact
     * number of bytes written. Therefore, querying SEEK_CUR after a write()
     * reflects the updated end-of-file position.
     */
    off_t offset = lseek(fd, 0, SEEK_CUR);
    if (offset == -1) {
        perror("lseek");
        close(fd);
        return EXIT_FAILURE;
    }

    printf("New file offset: %lld\n", (long long)offset);

    close(fd);
    return EXIT_SUCCESS;
}