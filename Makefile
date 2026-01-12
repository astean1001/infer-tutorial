CC=clang
CFLAGS=-Wall -Wextra -g -O0 -fno-omit-frame-pointer -gdwarf-4

all: uaf bof cmd_injection demo

demo: uaf_demo bof_demo cmd_injection_demo

uaf: uaf.c
	$(CC) $(CFLAGS) -fsanitize=address $< -o $@

bof: bof.c
	$(CC) $(CFLAGS) -fsanitize=address $< -o $@

cmd_injection: cmd_injection.c
	$(CC) $(CFLAGS) -fsanitize=address $< -o $@

uaf_demo: uaf.c
	$(CC) $(CFLAGS) $< -o $@

bof_demo: bof.c
	$(CC) $(CFLAGS) $< -o $@

cmd_injection_demo: cmd_injection.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f uaf bof cmd_injection uaf_demo bof_demo cmd_injection_demo
