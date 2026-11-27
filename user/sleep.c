#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if (argc < 2) {
    fprintf(2, "Usage: sleep ms\n");
    exit(1);
  }
  int ms = atoi(argv[1]);
  pause(ms);
  exit(0);
}