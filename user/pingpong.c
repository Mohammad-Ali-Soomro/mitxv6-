#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
  int p2c[2]; // Pipe: Parent to Child
  int c2p[2]; // Pipe: Child to Parent
  char buf[1]; // Buffer to hold the byte we send

  // Create two pipes
  if(pipe(p2c) < 0 || pipe(c2p) < 0){
    fprintf(2, "pipe failed\n");
    exit(1);
  }

  int pid = fork();

  if(pid < 0) {
    fprintf(2, "fork failed\n");
    exit(1);
  }

  if(pid == 0) { 
    // === CHILD PROCESS ===
    // Close unused ends to save file descriptors (good practice)
    close(p2c[1]); 
    close(c2p[0]);

    // Read 1 byte from Parent
    if(read(p2c[0], buf, 1) != 1){
        fprintf(2, "child read failed\n");
        exit(1);
    }
    
    // Print PID and message
    printf("%d: received ping\n", getpid());
    
    // Send 1 byte back to Parent
    write(c2p[1], "x", 1);
    
    // Close remaining ends and exit
    close(p2c[0]);
    close(c2p[1]);
    exit(0);
  } else { 
    // === PARENT PROCESS ===
    // Close unused ends
    close(p2c[0]);
    close(c2p[1]);

    // Send 1 byte to Child
    write(p2c[1], "x", 1);
    
    // Read 1 byte from Child
    if(read(c2p[0], buf, 1) != 1){
        fprintf(2, "parent read failed\n");
        exit(1);
    }
    
    // Print PID and message
    printf("%d: received pong\n", getpid());
    
    // Close remaining ends and wait
    close(p2c[1]);
    close(c2p[0]);
    wait(0); 
    
    exit(0);
  }
}