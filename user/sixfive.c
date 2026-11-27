#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"

int
main(int argc, char *argv[])
{
  if (argc < 2) {
    fprintf(2, "Usage: sixfive arg\n");
    exit(1);
  }
  for (int i = 1; i < argc; i++) {
    int fd = open(argv[i], O_RDONLY);
    int number = 0;
    char ch;
    while (read(fd, &ch, 1) == 1) {
      if (strchr(" -\r\t\n./,", ch) != 0) {
        if (number % 6 == 0 || number % 5 == 0) {
          fprintf(1, "%d\n", number);
        }
        number = 0; // Reset number after processing
      } else if ('0' <= ch && ch <= '9') {
        number = number * 10 + (ch - '0');
      } else {
        // fprintf(2, "Invalid character: %c\n", ch);
        // exit(1);
      }
    }
    if (number != 0) { // Handle the last number if file doesn't end with a delimiter
      if (number % 6 == 0 || number % 5 == 0) {
        fprintf(1, "%d\n", number);
      }
    }
  }
  exit(0);
}