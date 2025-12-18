#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

void
test(char *s, int x)
{
  if(!x){
    printf("%s: failed\n", s);
    exit(1);
  }
}

int
main(int argc, char *argv[])
{
  int fd1, fd2;
  char buf[4];

  printf("symlinktest: start\n");

  test("symlink", symlink("testsymlink", "testsymlink.sym") == 0);
  test("symlink", symlink("testsymlink", "testsymlink.sym") < 0);

  fd1 = open("testsymlink", O_CREATE | O_RDWR);
  test("open", fd1 >= 0);
  test("write", write(fd1, "abcd", 4) == 4);
  
  test("symlink", symlink("testsymlink", "testsymlink.2") == 0);
  fd2 = open("testsymlink.2", O_RDWR);
  test("open symlink", fd2 >= 0);
  test("read symlink", read(fd2, buf, 4) == 4);
  test("read content", buf[0] == 'a');

  test("unlink", unlink("testsymlink.2") == 0);
  test("symlink", symlink("testsymlink", "testsymlink.2") == 0);
  test("unlink", unlink("testsymlink.2") == 0);

  test("symlink", symlink("nonexistent", "testsymlink.3") == 0);
  fd2 = open("testsymlink.3", O_RDWR);
  test("open invalid symlink", fd2 < 0);

  test("symlink", symlink("testsymlink.4", "testsymlink.5") == 0);
  test("symlink", symlink("testsymlink.5", "testsymlink.4") == 0);
  fd2 = open("testsymlink.4", O_RDWR);
  test("open recursive symlink", fd2 < 0);

  printf("symlinktest: ok\n");
  exit(0);
}
