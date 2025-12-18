#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// Recursive function to filter primes
void sieve(int pleft[2]) {
  int p;
  int n;
  
  close(pleft[1]); // Close write end of left pipe (we only read from it)

  // Read the first number (this is a prime)
  if (read(pleft[0], &p, sizeof(p)) != sizeof(p)) {
    close(pleft[0]); // Nothing left to read
    exit(0);
  }

  printf("prime %d\n", p);

  // Create a pipe to the next child
  int pright[2];
  pipe(pright);

  if (fork() == 0) {
    // === RIGHT CHILD (Next Stage) ===
    // It treats 'pright' as its 'pleft'
    sieve(pright); 
  } else {
    // === CURRENT PROCESS ===
    close(pright[0]); // Close read end of right pipe (we only write to it)
    
    // Read numbers from left, filter them, pass to right
    while (read(pleft[0], &n, sizeof(n)) == sizeof(n)) {
      if (n % p != 0) { // If not divisible by current prime
        write(pright[1], &n, sizeof(n));
      }
    }
    
    close(pleft[0]); // Done reading from left
    close(pright[1]); // Done writing to right
    wait(0); // Wait for child to finish
    exit(0);
  }
}

int main(int argc, char *argv[]) {
  int p[2];
  pipe(p);

  if (fork() == 0) {
    // First stage of the sieve
    sieve(p);
  } else {
    // Main process: Feed numbers 2..35 into the pipe
    close(p[0]); // Close read end
    for (int i = 2; i <= 35; i++) {
      write(p[1], &i, sizeof(i));
    }
    close(p[1]); // Done writing
    wait(0);
  }
  exit(0);
}