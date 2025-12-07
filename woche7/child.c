#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s p2c[0] p2c[1] c2p[0] c2p[1]\n", argv[0]);
        return 1;
    }

    int p2c[2];
    int c2p[2];

    p2c[0] = atoi(argv[1]);
    p2c[1] = atoi(argv[2]);
    c2p[0] = atoi(argv[3]);
    c2p[1] = atoi(argv[4]);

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
    return 0;
}
