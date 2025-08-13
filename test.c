#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char **argv) {
  FILE *f = fopen("/etc/hosts", "r");
  if (f) {
    char buf[16];
    fread(buf, 1, sizeof(buf), f);
    fclose(f);
  }
  struct stat st;
  stat("/tmp", &st);
  return 0;
}
