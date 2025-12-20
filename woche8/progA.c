#include <stdio.h>
#include <stdlib.h> // For getenv
#include <string.h>
#include <unistd.h> // For access

#define MAX_LINE_LENGTH 1024
#define MAX_PATH_LENGTH 4096 // A reasonable size for a path

// Function to check if a program exists in the PATH
int is_program_in_path(const char *program_name);

int main() {
  char line[MAX_LINE_LENGTH];

  while (fgets(line, sizeof(line), stdin) != NULL) {
    // Remove trailing newline character if it exists
    line[strcspn(line, "\n")] = '\0';
    if (!is_program_in_path(line)) {
      fprintf(stderr, "%s: command not found\n", line);
    }
  }

  return 0;
}

// Function to check if a program exists in the PATH
int is_program_in_path(const char *program_name) {
  char *path_env = getenv("PATH");
  if (path_env == NULL) {
    return 0; // PATH environment variable not set
  }

  // Make a copy of PATH because strtok modifies the string
  char path_copy[MAX_PATH_LENGTH];
  strncpy(path_copy, path_env, sizeof(path_copy) - 1);
  path_copy[sizeof(path_copy) - 1] = '\0';

  char *dir = strtok(path_copy, ":");
  while (dir != NULL) {
    char full_path[MAX_PATH_LENGTH];
    // Construct full path: directory/program_name
    snprintf(full_path, sizeof(full_path), "%s/%s", dir, program_name);

    // Check if the file exists and is executable
    if (access(full_path, X_OK) == 0) {
      return 1; // Program found and is executable
    }
    dir = strtok(NULL, ":");
  }

  return 0; // Program not found in PATH
}
