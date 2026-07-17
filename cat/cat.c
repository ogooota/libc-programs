#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
	char *errmsg = "usage: cat [filename]\n";
	int errmsglen = strlen(errmsg);

	if (argc < 2) {
		write(1, errmsg, errmsglen);
		return -1;
	}

	char *fname = argv[1];

	int fd = open(fname, O_RDONLY, 0666);
	if (fd < 0) {
		perror("open");
		return -1;
	}

	char buf[4096];
	memset(buf, 0, sizeof(buf));

	ssize_t buflen = -1;

	while ((buflen = read(fd, buf, sizeof(buf))) != 0) {
		if (buflen < 0) {
			perror("read");
			return -1;
		}
		write(1, buf, buflen);
	}

	close(fd);

	return 0;
}

