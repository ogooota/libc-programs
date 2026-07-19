#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>

static volatile int running = 1;

void turnoff(int dummy) {
  running = 0;
}

long arglist_size(int argc, char **argv) {
  long size = 0;
  for (int i = 1; i < argc; i++) {
    size += strlen(argv[i]);
  }
  return size;
}

int main(int argc, char **argv) {
  signal(SIGINT, turnoff);

  if (argc == 1) {
    for (;running;) {
      write(1, "y\n", 2); //...
    }
  }
  
  long size = arglist_size(argc, argv);

  char *buffer = malloc((sizeof(char) * size) + 1);
  if (!buffer) {
    perror("malloc");
    return -1;
  }

  int offset = 0;

  for (int i = 1; i < argc; i++) {
    int len = strlen(argv[i]);
    memcpy(buffer + offset, argv[i], len);
    buffer[offset + len] = ' ';
    offset += len + 1;
  }

  for (;running;) {
    write(1, buffer, offset);
    write(1, "\n", 1);
  }

  free(buffer);

	return 0; // never reached anyways... LMAO
}
