#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/param.h"

int main(int argc, char *argv[]) {
  char *new_argv[MAXARG];
  char buf[512]; // Buffer for reading input
  int i;

  if (argc < 2) {
    fprintf(2, "Usage: xargs <command>\n");
    exit(1);
  }

  // 1. Copy initial arguments from command line (e.g., "echo", "bye")
  // argv[0] is "xargs", so we start from argv[1]
  for (i = 1; i < argc; i++) {
    new_argv[i - 1] = argv[i];
  }
  int base_idx = argc - 1; // The index where we will append new args

  // 2. Read input char by char to parse lines
  int n;
  int buf_idx = 0;
  while ((n = read(0, &buf[buf_idx], 1)) > 0) {
    // If we hit a newline, we have a complete argument
    if (buf[buf_idx] == '\n') {
      buf[buf_idx] = 0; // Null terminate string
      
      // Add it to the argument list
      new_argv[base_idx] = buf; 
      new_argv[base_idx + 1] = 0; // Null terminate array

      // Fork and exec the command
      if (fork() == 0) {
        exec(new_argv[0], new_argv);
        exit(1);
      }
      wait(0);

      // Reset buffer for next line
      buf_idx = 0;
    } else {
      buf_idx++;
    }
  }
  exit(0);
}