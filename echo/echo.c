#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>

long arglist_size(int argc, char **argv) {
  long size = 0;
  for (int i = 1; i < argc; i++)
    size += strlen(argv[i]);
  return size;
}

int main(int argc, char *argv[]) {
	if (argc < 2) {
		write(1, "\n", 1);
		return 0;
	}
  // No more limitation.
  long total = arglist_size(argc, argv);

  char *buf = malloc((sizeof(char) * total) + 1);
  if (!buf) {
    perror("malloc");
    return -1;
  }
	
	int offset = 0;

	for (int i = 1; i < argc; i++) {
		int len = strlen(argv[i]);
		memcpy(buf + offset, argv[i], len);
		buf[offset + len] = ' ';
		offset += len + 1;
	}

	write(1, buf, offset);
	write(1, "\n", 1);

  free(buf);

	return 0;
}
