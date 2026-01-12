// uaf.c  (교육용 PoC: UAF로 권한/데이터 무결성 붕괴 "체감" 데모)
//
// Build (UAF 검출): clang -g -O0 -fsanitize=address -fno-omit-frame-pointer uaf.c -o uaf_asan
// Run               : ./uaf_asan
//
// Build (피해 관찰): clang -g -O0 -fno-omit-frame-pointer uaf.c -o uaf_demo
// Run               : ./uaf_demo
//
// 주의: uaf_demo는 의도적으로 취약하며, 로컬 격리 환경에서만 실행하십시오.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int is_admin;           // 0 or 1
  char secret[32];        // "secret" data
} Session;

typedef struct {
  // Session과 크기/레이아웃을 비슷하게 만들어서 힙 재사용 시 덮어쓰기 유도
  int fake_is_admin;
  char payload[32];
} Attacker;

static void privileged_action(Session *s) {
  if (s->is_admin) {
    printf("[+] ADMIN ACTION: secret='%s'\n", s->secret);
  } else {
    printf("[-] not admin. denied.\n");
  }
}

int main(void) {
  // 1) 정상 세션 생성
  Session *s = (Session *)malloc(sizeof(Session));
  s->is_admin = 0;
  snprintf(s->secret, sizeof(s->secret), "FLAG{demo_secret}");
  printf("[*] session @%p (size=%zu)\n", (void*)s, sizeof(Session));

  // 2) 정상 동작 확인
  privileged_action(s);

  // 3) 세션 해제 (취약점의 시작)
  free(s);

  // 4) 공격자 객체를 같은 크기로 할당해 힙 슬롯 재사용 유도
  Attacker *a = (Attacker *)malloc(sizeof(Attacker));
  a->fake_is_admin = 1;
  snprintf(a->payload, sizeof(a->payload), "LEAKED_BY_UAF");
  printf("[*] attacker @%p (size=%zu)\n", (void*)a, sizeof(Attacker));

  // 5) UAF: 해제된 세션 포인터 s를 계속 사용
  //    (ASAN 빌드에서는 여기서 명확히 잡힙니다.)
  printf("[*] UAF read: s->is_admin=%d\n", s->is_admin);
  privileged_action(s);

  // 정리
  free(a);
  return 0;
}
