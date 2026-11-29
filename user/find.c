#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "kernel/stat.h"
#include "kernel/param.h"

char*
fmtname(char *path)
{
  char *p;
  for(p=path+strlen(path); p >= path && *p != '/'; p--)
    ;
  p++;
  return p;
}


void find(char *path, char *filename, char **exec_argv) {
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
      // if exec_argv has command
      if (exec_argv != 0 && exec_argv[0] != 0) {
        // execute the command with the found file as an argument
        int pid = fork();
        if (pid == 0) {
          // child process
          // add the buf to the exec_argv
          int i = 0;
          while (exec_argv[i] != 0) {
            i++;
          }
          exec_argv[i] = buf;
          exec(exec_argv[0], exec_argv);
          fprintf(2, "find: exec failed\n");
          exit(1);
        } else if (pid < 0) {
          fprintf(2, "find: fork failed\n");
          exit(1);
        } else {
          wait(0); // wait for the child process to finish
        }
      } else {
        printf("%s\n", buf);
      }
    }

    if (strcmp(fmtname(buf), ".") == 0 ||
      strcmp(fmtname(buf), "..") == 0) {
      continue;
    }

    if (st.type == T_DIR) {
      find(buf, filename, exec_argv);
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

  char *exec_argv[MAXARG];
  // if -exec, then read exec_argv
  if (argc > 3 && strcmp(argv[3], "-exec") == 0) {
    int i;
    for (i = 4; i < argc; i++) {
      exec_argv[i - 4] = argv[i];
    }
    exec_argv[i - 4] = 0; // null terminate
  }

  char *path = argv[1];
  char *filename = argv[2];
  find(path, filename, exec_argv);
  exit(0);
}