#include "types.h"
#include "user.h"

#define PGSIZE 4096

int
main(void)
{
  char *p = sbrk(2 * PGSIZE);
  int pid;

  if(p == (char*)-1){
    printf(1, "sbrk failed\n");
    exit();
  }
  p = (char*)(((uint)p + PGSIZE - 1) & ~(PGSIZE - 1));
  *p = 1;
  printf(1, "before protection:\n");
  pageinfo((int)p);
  if(setreadonly((int)p) < 0){
    printf(1, "setreadonly failed\n");
    exit();
  }
  printf(1, "after protection:\n");
  pageinfo((int)p);
  pid = fork();
  if(pid == 0){
    printf(1, "child: writing to read-only page\n");
    *p = 2;
    printf(1, "ERROR: write succeeded\n");
    exit();
  }
  if(pid > 0){
    wait();
    printf(1, "parent: child page-fault test finished\n");
  }
  exit();
}
