#include <unistd.h>
#include <string.h>

int main(int argc, char *argv[]) {
	if (argc < 2) {
		write(1, "\n", 1);
		return 0;
	}
	// This limits the size of the message to 4096 characters.
	char buf[4096];
	memset(buf, 0, sizeof(buf));
	
	int offset = 0;

	for (int i = 1; i < argc; i++) {
		int len = strlen(argv[i]);
		memcpy(buf + offset, argv[i], len);
		buf[offset + len] = ' ';
		offset += len + 1;
	}

	write(1, buf, offset);
	write(1, "\n", 1);

	return 0;
}
