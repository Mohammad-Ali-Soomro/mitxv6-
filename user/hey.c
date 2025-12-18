#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
  printf("Hey, I am running on xv6!\n");
  
  // Call the new system call
  int y = getyear();
  
  printf("The kernel says the year is: %d\n", y);
  exit(0);
}