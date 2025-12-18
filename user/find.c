#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

void find(char *path, char *target) {
  char buf[512], *p;
  int fd;
  struct dirent de;
  struct stat st;

  // 1. Open the current path
  if((fd = open(path, 0)) < 0){
    fprintf(2, "find: cannot open %s\n", path);
    return;
  }

  // 2. Get info about the path
  if(fstat(fd, &st) < 0){
    fprintf(2, "find: cannot stat %s\n", path);
    close(fd);
    return;
  }

  // 3. Process based on type
  switch(st.type){
  case T_FILE:
    // If it's a file, check if the name matches the target
    // We need to extract the filename from the full path first
    {
      char *name = path;
      for(int i=strlen(path)-1; i>=0; i--){
        if(path[i] == '/'){
          name = &path[i+1];
          break;
        }
      }
      if(strcmp(name, target) == 0){
        printf("%s\n", path);
      }
    }
    break;

  case T_DIR:
    // If it's a directory, look inside
    if(strlen(path) + 1 + DIRSIZ + 1 > sizeof(buf)){
      printf("find: path too long\n");
      break;
    }
    strcpy(buf, path);
    p = buf + strlen(buf);
    *p++ = '/'; // Add a slash to the end of the path

    // Loop through directory entries
    while(read(fd, &de, sizeof(de)) == sizeof(de)){
      if(de.inum == 0)
        continue;
      
      // Prevent infinite recursion: Skip "." and ".."
      if(strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
        continue;

      // Build the full path to the child file
      memmove(p, de.name, DIRSIZ);
      p[DIRSIZ] = 0; // Null terminate

      // Recursively call find on the child
      find(buf, target);
    }
    break;
  }
  close(fd);
}

int main(int argc, char *argv[]) {
  if(argc < 3){
    fprintf(2, "Usage: find <path> <filename>\n");
    exit(1);
  }
  find(argv[1], argv[2]);
  exit(0);
}