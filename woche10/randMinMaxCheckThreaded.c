#include <limits.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Globale Variablen
int curMin = INT_MAX;
int curMax = INT_MIN;
int stop = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Thread 1: Erzeugt Zufallszahlen und aktualisiert Min/Max
static void *genRandAndDetMinMax(void *arg) {
  while (!stop) {
    int r = rand();

    pthread_mutex_lock(&mutex);
    if (r < curMin)
      curMin = r;
    if (r > curMax)
      curMax = r;
    pthread_mutex_unlock(&mutex);
  }
  return NULL;
}

// Thread 2: Gibt die Werte sekündlich aus
static void *displayActFindings(void *arg) {
  while (!stop) {
    sleep(1);

    pthread_mutex_lock(&mutex);
    int m = curMin;
    int M = curMax;
    pthread_mutex_unlock(&mutex);

    if (m != INT_MAX) {
      printf("[0,%d], %d, %d\n", RAND_MAX, m, M);
    }
  }
  return NULL;
}

int main() {
  pthread_t t1, t2;

  // Threads starten
  if (pthread_create(&t1, NULL, genRandAndDetMinMax, NULL) != 0)
    return 1;
  if (pthread_create(&t2, NULL, displayActFindings, NULL) != 0)
    return 1;

  printf(
      "Drücken Sie die Eingabetaste (Enter), um das Programm zu beenden...\n");
  getchar();

  stop = 1;

  // Auf Beendigung der Threads warten
  pthread_join(t1, NULL);
  pthread_join(t2, NULL);

  pthread_mutex_destroy(&mutex);

  return 0;
}
