#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
  int p2c[2];
  int c2p[2];

  if (pipe(p2c) == -1) {
    perror("pipe p2c");
    return 1;
  }

  if (pipe(c2p) == -1) {
    perror("pipe c2p");
    return 1;
  }

  pid_t pid = fork();

  if (pid == -1) {
    perror("fork");
    return 1;
  }

  if (pid == 0) {
    char p2c_0_str[10];
    char p2c_1_str[10];
    char c2p_0_str[10];
    char c2p_1_str[10];

    snprintf(p2c_0_str, 10, "%d", p2c[0]);
    snprintf(p2c_1_str, 10, "%d", p2c[1]);
    snprintf(c2p_0_str, 10, "%d", c2p[0]);
    snprintf(c2p_1_str, 10, "%d", c2p[1]);

    execlp("./child", "child", p2c_0_str, p2c_1_str, c2p_0_str, c2p_1_str, NULL);
    perror("execlp");
    return 1;
  } else {
    // Parent process
    int i = 1;

    while (i < 1500) {
      i += 4;

      // Write i*i to p2c pipe
      if (write(p2c[1], &(int){i * i}, sizeof(int)) == -1) {
        perror("write to p2c");
        return 1;
      }

      // Read from c2p pipe
      if (read(c2p[0], &i, sizeof(i)) == -1) {
        perror("read from c2p");
        return 1;
      }
      printf("Text Parent: %d\n", i);
    }
    // Send termination signal to child
    if (write(p2c[1], &(int){-1}, sizeof(int)) == -1) {
      perror("write to p2c");
      return 1;
    }

    waitpid(pid, NULL, 0);

    close(p2c[0]);
    close(p2c[1]);
    close(c2p[0]);
    close(c2p[1]);
  }
  return 0;
}
