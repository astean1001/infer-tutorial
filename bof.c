// bof.c  (교육용 PoC: stack BOF로 인증 플래그 오염 "체감" 데모)
//
// Build(검출): clang -g -O0 -fsanitize=address -fno-omit-frame-pointer bof.c -o bof_asan
// Run          : ./bof_asan A
//
// Build(피해): clang -g -O0 -fno-omit-frame-pointer bof.c -o bof_demo
// Run(정상)   : ./bof_demo hello
// Run(피해)   : ./bof_demo $(python3 - <<'PY'\nprint("A"*80)\nPY)
//
// 주의: bof_demo는 의도적으로 취약하며, 로컬 격리 환경에서만 실행하십시오.

#include <stdio.h>
#include <string.h>

static void sensitive_operation(void) {
  puts("[+] SENSITIVE: you accessed protected data!");
}

static void login_and_do(const char *input) {
  int authenticated = 0;
  char buf[32];

  printf("[*] &buf=%p, &authenticated=%p\n", (void*)buf, (void*)&authenticated);

  // 취약점: 길이 체크 없이 복사 → buf를 넘쳐서 authenticated까지 덮어쓸 수 있음
  strcpy(buf, input);

  // 정상 로직이라면 특정 패스워드일 때만 1로 바뀌어야 함
  if (strcmp(buf, "letmein") == 0) authenticated = 1;

  printf("[*] authenticated=%d\n", authenticated);

  if (authenticated) {
    sensitive_operation();
  } else {
    puts("[-] denied.");
  }
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "usage: %s <input>\n", argv[0]);
    return 1;
  }
  login_and_do(argv[1]);
  return 0;
}
