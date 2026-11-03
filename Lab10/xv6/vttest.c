#include "types.h"
#include "user.h"

#define PGSIZE 4096

int
main(void)
{
  char *p = sbrk(PGSIZE);
  int va;

  if(p == (char*)-1){
    printf(1, "sbrk failed\n");
    exit();
  }
  p[0] = 7;
  p[17] = 9;
  va = (int)p;
  printf(1, "vtop(0x%x) = 0x%x\n", va, vtop(va));
  printf(1, "vtop(0x%x) = 0x%x\n", va + 17, vtop(va + 17));
  printf(1, "vtop(unmapped 0x%x) = %d\n", 0x40000000, vtop(0x40000000));
  sbrk(-PGSIZE);
  exit();
}
