#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 1024
#define MAX_PATH_LENGTH 4096
#define MAX_ARGS 128

// Linked list for storing process information
typedef struct ll_t {
  pid_t pid;
  char **cmd;
  struct ll_t *next;
} ll_t;

ll_t *process_list_head = NULL;

pid_t background_pids[MAX_ARGS];
int bg_pid_count = 0;

// Function to print the process list
void procShow() {
  ll_t *current = process_list_head;
  if (current == NULL) {
    printf("No processes in the list.\n");
    return;
  }
  printf("PID\tCommand\n");
  while (current != NULL) {
    printf("%d\t", current->pid);
    if (current->cmd != NULL) {
      for (int i = 0; current->cmd[i] != NULL; i++) {
        printf("%s ", current->cmd[i]);
      }
    }
    printf("\n");
    current = current->next;
  }
}

// Function to free the process list
void free_process_list() {
  ll_t *current = process_list_head;
  while (current != NULL) {
    ll_t *next = current->next;
    // Free the cmd array
    if (current->cmd != NULL) {
      for (int i = 0; current->cmd[i] != NULL; i++) {
        free(current->cmd[i]);
      }
      free(current->cmd);
    }
    free(current);
    current = next;
  }
}

// Function to add a new process to the linked list
void pAdd(pid_t pid, char *argv[]) {
  ll_t *newNode = (ll_t *)malloc(sizeof(ll_t));
  if (newNode == NULL) {
    perror("malloc");
    return;
  }

  newNode->pid = pid;

  // Copy argv
  int argc = 0;
  while (argv[argc] != NULL) {
    argc++;
  }
  newNode->cmd = (char **)malloc((argc + 1) * sizeof(char *));
  if (newNode->cmd == NULL) {
    perror("malloc");
    free(newNode);
    return;
  }
  for (int i = 0; i < argc; i++) {
    newNode->cmd[i] = strdup(argv[i]);
    if (newNode->cmd[i] == NULL) {
      perror("strdup");
      // Free previously allocated memory
      for (int j = 0; j < i; j++) {
        free(newNode->cmd[j]);
      }
      free(newNode->cmd);
      free(newNode);
      return;
    }
  }
  newNode->cmd[argc] = NULL;

  newNode->next = process_list_head;
  process_list_head = newNode;
}

// Finds the full path of a program in the PATH environment variable.
// Returns a dynamically allocated string with the full path if found, otherwise
// NULL.
char *get_program_full_path(const char *program_name) {
  if (program_name == NULL || program_name[0] == '\0') {
    return NULL; // Invalid program name
  }

  // If program_name contains a slash, it's a path; check directly.
  if (strchr(program_name, '/') != NULL) {
    if (access(program_name, X_OK) == 0) {
      return strdup(program_name);
    }
    return NULL;
  }

  char *path_env = getenv("PATH");
  if (path_env == NULL) {
    return NULL; // PATH environment variable not set
  }

  char path_copy[MAX_PATH_LENGTH];
  strncpy(path_copy, path_env, sizeof(path_copy) - 1);
  path_copy[sizeof(path_copy) - 1] = '\0';

  char *dir = strtok(path_copy, ":");
  while (dir != NULL) {
    char full_path[MAX_PATH_LENGTH];
    snprintf(full_path, sizeof(full_path), "%s/%s", dir, program_name);

    if (access(full_path, X_OK) == 0) {
      return strdup(full_path); // Return a copy of the full path
    }
    dir = strtok(NULL, ":");
  }

  return NULL; // Program not found
}

// SIGCHLD handler to reap terminated background processes
void handle_sigchld(int sig) {
  int saved_errno = errno;
  // Reap all children that have terminated.
  while (waitpid(-1, NULL, WNOHANG) > 0) {
  }
  errno = saved_errno;
}

void pDel() {
  ll_t *current = process_list_head;
  ll_t *prev = NULL;
  while (current != NULL) {
    if (kill(current->pid, 0) != 0 &&
        waitpid(current->pid, NULL, WNOHANG) != 0) {
      // Process does not exist
      ll_t *to_delete = current;
      if (prev == NULL) {
        process_list_head = current->next;
      } else {
        prev->next = current->next;
      }
      current = current->next;

      // Free memory for the deleted node
      if (to_delete->cmd != NULL) {
        for (int i = 0; to_delete->cmd[i] != NULL; i++) {
          free(to_delete->cmd[i]);
        }
        free(to_delete->cmd);
      }
      free(to_delete);
    } else {
      prev = current;
      current = current->next;
    }
  }
}

// Removes PIDs of terminated processes from the background_pids list and the
// process list
void prune_background_pids() {
  // Prune background_pids array
  int alive_count = 0;
  for (int i = 0; i < bg_pid_count; i++) {
    // kill with signal 0 checks if the process still exists
    if (kill(background_pids[i], 0) == 0) {
      background_pids[alive_count++] = background_pids[i];
    } else {
      printf("Background process %d reaped.\n", background_pids[i]);
    }
  }
  bg_pid_count = alive_count;

  // Prune the process list
  pDel();
}

int main() {
  char line[MAX_LINE_LENGTH];
  char *argv[MAX_ARGS];
  int argc;

  // Register signal handler for SIGCHLD
  struct sigaction sa;
  sa.sa_handler = &handle_sigchld;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
  if (sigaction(SIGCHLD, &sa, 0) == -1) {
    perror("sigaction");
    exit(1);
  }

  while (1) {
    // Before printing prompt, clean up any terminated background jobs
    prune_background_pids();

    // Print prompt
    printf("> ");
    fflush(stdout);

    if (fgets(line, sizeof(line), stdin) == NULL) {
      // End of input (Ctrl+D), treat as exit
      strcpy(line, "exit");
    }

    // Remove trailing newline
    line[strcspn(line, "\n")] = '\0';

    // An empty line should be ignored
    if (line[0] == '\0') {
      continue;
    }

    // Tokenize the input line to get command and arguments
    argc = 0;
    char *token = strtok(line, " \t\n\r");
    while (token != NULL && argc < MAX_ARGS - 1) {
      argv[argc++] = token;
      token = strtok(NULL, " \t\n\r");
    }
    argv[argc] = NULL; // Null-terminate the argument list

    if (argc == 0) {
      // Only whitespace was entered
      continue;
    }

    // Handle "exit" command
    if (strcmp(argv[0], "exit") == 0) {
      printf("Terminating background processes...\n");
      // Terminate all background processes
      for (int i = 0; i < bg_pid_count; i++) {
        printf("Sending SIGTERM to background process %d\n",
               background_pids[i]);
        kill(background_pids[i], SIGTERM);
      }

      // Wait 2 seconds
      printf("Waiting 2 seconds for graceful termination...\n");
      sleep(2);

      // Kill any remaining processes
      prune_background_pids(); // Update list of running processes
      for (int i = 0; i < bg_pid_count; i++) {
        printf("Background process %d did not terminate, sending SIGKILL...\n",
               background_pids[i]);
        kill(background_pids[i], SIGKILL);
      }
      printf("Exiting shell.\n");
      free_process_list();
      break;
    }

    if (strcmp(argv[0], "ps") == 0) {
      procShow();
      continue;
    }

    // Check if it's a background process
    int is_background = 0;
    if (argc > 0 && strcmp(argv[argc - 1], "&") == 0) {
      is_background = 1;
      argv[argc - 1] = NULL; // Remove "&" from arguments
      argc--;
    }

    // Find the full path of the command
    char *full_path = get_program_full_path(argv[0]);

    if (full_path == NULL) {
      fprintf(stderr, "%s: command not found\n", argv[0]);
      continue;
    }

    pid_t pid = fork();

    if (pid == -1) {
      // Fork failed
      perror("fork");
      free(full_path);
    } else if (pid == 0) {
      // Child process
      execv(full_path, argv);
      // execv only returns if there is an error
      perror("execv");
      free(full_path);
      exit(EXIT_FAILURE);
    } else {
      // Parent process
      pAdd(pid, argv); // Add process to our list
      free(full_path);
      if (is_background) {
        if (bg_pid_count < MAX_ARGS) {
          background_pids[bg_pid_count++] = pid;
          printf("Started background process with PID %d\n", pid);
        } else {
          fprintf(stderr, "Max background processes reached. Cannot run new "
                          "process in background.\n");
          // Kill the just-forked process as we can't track it
          kill(pid, SIGKILL);
        }
      } else {
        // Foreground process
        int status;
        if (waitpid(pid, &status, 0) == -1) {
          perror("waitpid");
        }
      }
    }
  }
  return 0;
}
