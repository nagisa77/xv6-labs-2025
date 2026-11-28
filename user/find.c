#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "kernel/stat.h"

char*
fmtname(char *path)
{
  char *p;
  for(p=path+strlen(path); p >= path && *p != '/'; p--)
    ;
  p++;
  return p;
}


void find(char *path, char *filename) {
  int fd;
  struct dirent de;
  struct stat st;
  char buf[512], *p;

  if ((fd = open(path, O_RDONLY)) < 0) {
    fprintf(2, "find: cannot open %s\n", path);
    exit(1);
  }

  if (fstat(fd, &st) < 0) {
    fprintf(2, "find: cannot stat %s\n", path);
    exit(1);
  }

  if (st.type != T_DIR) {
    fprintf(2, "find: arg path is not a dir %s\n", path);
    exit(1);
  }

  if (strlen(path) + 1 + DIRSIZ + 1 > sizeof buf) {
    fprintf(2, "find: path too long\n");
    exit(1);
  }

  strcpy(buf, path);
  p = buf + strlen(buf);
  *p++ = '/';
  while (read(fd, &de, sizeof(de)) == sizeof(de)) {
    if(de.inum == 0)
      continue;
    memmove(p, de.name, DIRSIZ);
    p[DIRSIZ] = 0;
    if(stat(buf, &st) < 0){
      printf("find: cannot stat %s\n", buf);
      continue;
    }
    // printf("%s %d %d %d\n", fmtname(buf), st.type, st.ino, (int) st.size);
    // printf("buf: %s, fmtname: %s,filename: %s, \n", buf, fmtname(buf), filename); 
    if (strcmp(fmtname(buf), filename) == 0) {
      printf("%s\n", buf);
    }

    if (strcmp(fmtname(buf), ".") == 0 ||
      strcmp(fmtname(buf), "..") == 0) {
      continue;
    }

    if (st.type == T_DIR) {
      find(buf, filename);
    }
  }
}

int
main(int argc, char *argv[])
{
  if (argc < 3) {
    fprintf(2, "Usage: find [path] [name]\n");
    exit(1);
  }

  char *path = argv[1];
  char *filename = argv[2];
  find(path, filename);
  exit(0);
}