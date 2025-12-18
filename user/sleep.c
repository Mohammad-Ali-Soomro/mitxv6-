#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
  // 1. Check if the user passed an argument
  if(argc < 2){
    fprintf(2, "Usage: sleep ticks\n");
    exit(1);
  }

  // 2. Convert string argument to integer (atoi) and call system call
  int ticks = atoi(argv[1]);
  sleep(ticks);

  // 3. Exit successfully
  exit(0);
}