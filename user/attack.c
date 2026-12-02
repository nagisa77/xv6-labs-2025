#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"
#include "kernel/riscv.h"

int
main(int argc, char *argv[])
{
  // Your code here.
  char *data = sbrk(2 * 4096);
  printf("%s\n", data + 32);
  exit(0);
}
