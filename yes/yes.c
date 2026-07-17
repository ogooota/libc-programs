#include <unistd.h>

// Basic impl for yes
int main(void) {
	for (;;) {
		write(1, "y\n", 2);
	}
	return 0; // never reached anyways... LMAO
}
