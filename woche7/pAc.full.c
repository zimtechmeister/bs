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
    // Child process
    int i;
    while (1) {
      // Read from p2c pipe
      if (read(p2c[0], &i, sizeof(i)) == -1) {
        perror("read from p2c");
        return 1;
      }
      printf("Text Child: %d\n", i);

      if (i < 0) {
        return 0;
      }

      i *= 3;

      // Write back to parent
      if (write(c2p[1], &i, sizeof(i)) == -1) {
        perror("write to c2p");
        return 1;
      }
    }
    close(p2c[0]);
    close(p2c[1]);
    close(c2p[0]);
    close(c2p[1]);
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
