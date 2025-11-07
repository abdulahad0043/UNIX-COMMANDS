#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

int main() {
    int pipefd[2];
    pid_t pid1, pid2;

    if (pipe(pipefd) == -1) {
        perror("pipe failed");
        return 1;
    }

    pid1 = fork();
    if (pid1 < 0) {
        perror("fork1 failed");
        return 1;
    }

    if (pid1 == 0) {
        // Child 1: grep "m" < input.txt -> pipe
        close(pipefd[0]);          // close read end
        dup2(pipefd[1], 1);        // stdout (1) -> pipe write end
        close(pipefd[1]);

        int fd = open("input.txt", O_RDONLY);
        if (fd < 0) {
            perror("open input.txt failed");
            exit(1);
        }
        dup2(fd, 0);               // stdin (0) <- input.txt
        close(fd);

        execlp("grep", "grep", "m", (char *)NULL);
        perror("execlp grep failed");
        exit(1);
    }

    pid2 = fork();
    if (pid2 < 0) {
        perror("fork2 failed");
        return 1;
    }

    if (pid2 == 0) {
        // Child 2: pipe -> sort -> output.txt
        close(pipefd[1]);          // close write end
        dup2(pipefd[0], 0);        // stdin (0) <- pipe read end
        close(pipefd[0]);

        int fd2 = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd2 < 0) {
            perror("open output.txt failed");
            exit(1);
        }
        dup2(fd2, 1);              // stdout (1) -> output.txt
        close(fd2);

        execlp("sort", "sort", (char *)NULL);
        perror("execlp sort failed");
        exit(1);
    }

    // Parent process
    close(pipefd[0]);
    close(pipefd[1]);

    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);

    printf("Filtered lines containing \"m\", sorted, and saved to output.txt\n");
    return 0;
}
