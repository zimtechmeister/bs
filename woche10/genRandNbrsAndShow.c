#include <stdio.h>
#include <stdlib.h>

void genRandNbrsAndShow(unsigned long N) {
  unsigned long count = 0;
  int current_val;

  int min_val = RAND_MAX;
  int max_val = 0;

  while (1) {
    current_val = rand();
    count++;

    if (current_val < min_val) {
      min_val = current_val;
    }
    if (current_val > max_val) {
      max_val = current_val;
    }

    if (count >= N) {
      printf("[%d, %d], %d, %d\n", 0, RAND_MAX, min_val, max_val);
    }
  }
}

// Beispiel main-Funktion zum Testen
int main() {
  unsigned long start_output_at = 100;

  printf("Starte Generator. Ausgabe beginnt nach %lu Zahlen...\n",
         start_output_at);

  genRandNbrsAndShow(start_output_at);

  return 0;
}
