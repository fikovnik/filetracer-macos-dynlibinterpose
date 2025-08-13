#define _DARWIN_C_SOURCE

#include <dirent.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static void log_line(const char *kind, const char *path) {
  printf("%s - %s\n", kind, path);
}

int my_open(const char *path, int oflag, ...) {
  mode_t mode = 0;
  if (oflag & O_CREAT) {
    va_list ap;
    va_start(ap, oflag);
    mode = (mode_t)va_arg(ap, int);
    va_end(ap);
  }
  log_line("open", path);
  return (oflag & O_CREAT) ? open(path, oflag, mode) : open(path, oflag);
}

int my_openat(int fd, const char *path, int oflag, ...) {
  mode_t mode = 0;
  if (oflag & O_CREAT) {
    va_list ap;
    va_start(ap, oflag);
    mode = (mode_t)va_arg(ap, int);
    va_end(ap);
  }
  log_line("openat", path);
  return (oflag & O_CREAT) ? openat(fd, path, oflag, mode)
                           : openat(fd, path, oflag);
}

FILE *my_fopen(const char *path, const char *mode) {
  log_line("fopen", path);
  return fopen(path, mode);
}

int my_stat(const char *path, struct stat *st) {
  log_line("stat", path);
  return stat(path, st);
}

int my_lstat(const char *path, struct stat *st) {
  log_line("lstat", path);
  return lstat(path, st);
}

int my_access(const char *path, int amode) {
  log_line("access", path);
  return access(path, amode);
}

int my_unlink(const char *path) {
  log_line("unlink", path);
  return unlink(path);
}

int my_rename(const char *oldp, const char *newp) {
  log_line("rename_src", oldp);
  log_line("rename_dst", newp);
  return rename(oldp, newp);
}

DIR *my_opendir(const char *path) {
  log_line("opendir", path);
  return opendir(path);
}

int my_execve(const char *path, char *const argv[], char *const envp[]) {
  log_line("execve", path);
  return execve(path, argv, envp);
}

// DYLD interpose (replacement, original)
#define DYLD_INTERPOSE(_repl, _orig)                                           \
  __attribute__((used)) static struct {                                        \
    const void *replacement;                                                   \
    const void *original;                                                      \
  } _interpose_##_orig __attribute__((section("__DATA,__interpose"))) = {      \
      (const void *)(unsigned long)&_repl,                                     \
      (const void *)(unsigned long)&_orig};

DYLD_INTERPOSE(my_open, open)
DYLD_INTERPOSE(my_openat, openat)
DYLD_INTERPOSE(my_fopen, fopen)
DYLD_INTERPOSE(my_stat, stat)
DYLD_INTERPOSE(my_lstat, lstat)
DYLD_INTERPOSE(my_access, access)
DYLD_INTERPOSE(my_unlink, unlink)
DYLD_INTERPOSE(my_rename, rename)
DYLD_INTERPOSE(my_opendir, opendir)
DYLD_INTERPOSE(my_execve, execve)
