#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

static std::string dirname_of(const std::string &p) {
  auto pos = p.find_last_of('/');
  return (pos == std::string::npos) ? "." : p.substr(0, pos);
}

int main(int argc, char **argv) {
  if (argc < 2) {
    std::fprintf(stderr, "Usage: %s <program> [args...]\n", argv[0]);
    return 2;
  }

  std::string self = argv[0];
  std::string lib = dirname_of(self) + "/libfiletracer.dylib";

  pid_t pid = fork();
  if (pid < 0) {
    perror("fork");
    return 1;
  }

  if (pid == 0) {
    setenv("DYLD_INSERT_LIBRARIES", lib.c_str(), 1);
    char fdstr[16];

    std::vector<char *> args;
    for (int i = 1; i < argc; ++i)
      args.push_back(argv[i]);
    args.push_back(nullptr);
    execvp(args[0], args.data());
    perror("execvp");
    _exit(127);
  }

  int status = 0;
  waitpid(pid, &status, 0);
  return (WIFEXITED(status) ? WEXITSTATUS(status) : 1);
}
