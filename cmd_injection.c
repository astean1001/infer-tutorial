// cmd_injection.c
// Build: clang -g -O0 cmd_injection.c -o cmd_injection
// Run  : ./cmd_injection "hello"
// PoC  : ./cmd_injection "hello; echo INJECTED; id"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void run_ls_on_user_input(const char *user) {
  // Intentionally vulnerable: user input concatenated into shell command.
  // This is a classic command injection pattern (CWE-78).
  char cmd[256];
  snprintf(cmd, sizeof(cmd), "echo Listing:%s; /bin/ls %s", user, user);

  fprintf(stderr, "[*] executing: %s\n", cmd);
  system(cmd); // sink
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "usage: %s <path>\n", argv[0]);
    return 1;
  }

  // Source: argv[1] is untrusted input.
  run_ls_on_user_input(argv[1]);
  return 0;
}
