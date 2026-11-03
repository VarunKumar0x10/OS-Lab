#include "types.h"
#include "user.h"

#define PGSIZE 4096

int
main(void)
{
  char *p;

  printf(1, "before allocation:\n");
  memstats();
  p = sbrk(2 * PGSIZE);
  if(p == (char*)-1){
    printf(1, "sbrk failed\n");
    exit();
  }
  p[0] = 1;
  p[PGSIZE] = 2;
  printf(1, "after allocating two pages:\n");
  memstats();
  if(sbrk(-2 * PGSIZE) == (char*)-1)
    printf(1, "release failed\n");
  printf(1, "after release:\n");
  memstats();
  exit();
}
