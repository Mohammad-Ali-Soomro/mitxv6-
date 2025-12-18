#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

int
main()
{
  char buf[512];
  int fd, i, blocks;
  uint tot;
  struct stat st;

  fd = open("big.file", O_CREATE | O_WRONLY);
  if(fd < 0){
    printf("bigfile: cannot open big.file\n");
    exit(1);
  }

  blocks = 0;
  while(1){
    *(int*)buf = blocks;
    int cc = write(fd, buf, sizeof(buf));
    if(cc <= 0)
      break;
    blocks++;
    if (blocks % 100 == 0)
      printf(".");
  }

  printf("\nwrote %d blocks\n", blocks);
  if(blocks > 16523) {
    printf("bigfile: file is too small\n");
    exit(1);
  }

  close(fd);
  fd = open("big.file", O_RDONLY);
  if(fd < 0){
    printf("bigfile: cannot re-open big.file\n");
    exit(1);
  }

  tot = 0;
  for(i = 0; i < blocks; i++){
    int cc = read(fd, buf, sizeof(buf));
    if(cc <= 0){
      printf("bigfile: read error at block %d\n", i);
      exit(1);
    }
    if(*(int*)buf != i){
      printf("bigfile: read the wrong data\n");
      exit(1);
    }
    tot += cc;
  }

  if(fstat(fd, &st) < 0){
    printf("bigfile: cannot stat big.file\n");
    exit(1);
  }

  close(fd);
  unlink("big.file");

  if(st.size != tot){
    printf("bigfile: size incorrect\n");
    exit(1);
  }

  printf("bigfile done; ok\n"); 
  exit(0);
}
