#include "flags.h"

#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <stdlib.h>

/*
 
-A, --show-all           equivalent to -vET
  -b, --number-nonblank    number nonempty output lines, overrides -n - DONE
  -e                       equivalent to -vE													- DONE
  -E, --show-ends          display $ at end of each line 							- DONE
  -n, --number             number all output lines										- DONE
  -s, --squeeze-blank      suppress repeated empty output lines				- DONE
  -t                       equivalent to -vT													- DONE
  -T, --show-tabs          display TAB characters as ^I								- DONE
  -u                       (ignored)																	- DONE
  -v, --show-nonprinting   use ^ and M- notation, except for LFD and TAB - DONE
      --help        display this help and exit
      --version     output version information and exit
*/

const char *flags = "AbeEnstTuv";

#define LINESIZE 100

// DISCLAIMER!: This program still does not work perfectly with stacked flags.
// TODO: Create a system for stacking flags.

int enumerate_all_lines(FILE *f) {
	char line[LINESIZE];
	memset(line, 0, LINESIZE);

	int line_cnt = 1;

	while (fgets(line, LINESIZE, f) != NULL) {
		printf("%d  %s", line_cnt++, line);
	}

	return 0;
}

int enumerate_nonempty_lines(FILE *f) {
	char line[LINESIZE];
	memset(line, 0, LINESIZE);

	int line_cnt = 1;

	while (fgets(line, LINESIZE, f) != NULL) {
		if (strlen(line) > 1) {
			printf("%d  %s", line_cnt++, line);
		}
		else {
			printf("%s", line);
		}
	}

	return 0;
}

int place_dollarsign(FILE *f) {
	char line[LINESIZE];
	memset(line, 0, sizeof(line));

	while (fgets(line, LINESIZE, f) != NULL) {
		int len = strlen(line);
		line[len - 1] = '$';
		line[len] = '\n';
		line[len + 1] = '\0';
		printf("%s", line);
	}
}

int show_tabs(FILE *f) {
	char line[LINESIZE];
	memset(line, 0, sizeof(line));

	while (fgets(line, sizeof(line), f) != NULL) {
		int len = strlen(line);
		for (int i = 0; i < len; i++) {
			if (line[i] == '\t') {
				putchar('^');
				putchar('I');
				continue;
			}
			putchar(line[i]);
		}
	}
}

int suppress_empty_lines(FILE *f) {
	char line[LINESIZE];
	memset(line, 0, sizeof(line));
	
	int line_cnt = 0;
	while (fgets(line, sizeof(line), f) != NULL) line_cnt++;
	rewind(f);

	char **viewed_lines = malloc(sizeof(char *) * line_cnt);
	if (!viewed_lines) {
		perror("malloc");
		return -1;
	}

	int i = 0;

	for (; i < line_cnt; i++) {
		viewed_lines[i] = malloc(sizeof(char) * LINESIZE);
		if (!viewed_lines[i]) {
			free(viewed_lines);
			perror("malloc");
			return -1;
		}
	}

	i = 0;
	while (fgets(line, sizeof(line), f) != NULL) {
		int len = strlen(line);
		if (len > 1)
			memcpy(viewed_lines[i++], line, len);
	}

	for (int j = 0; j < i; j++) 
		printf((j == i - 1) ? "%s" : "%s\n", viewed_lines[j]);
	
	for (i = 0; i < line_cnt; i++) 
		free(viewed_lines[i]);
	free(viewed_lines);

	return 0;
}

int execute_cat(int flags, FILE *f) {
	char line[LINESIZE];
	memset(line, 0, sizeof(line));

	if (flags & FLAG_ENUMERATE_ALL_LINES) {
		return enumerate_all_lines(f);
	}
	if (flags & FLAG_ENUMERATE_NONEMPTY_LINES) {
		return enumerate_nonempty_lines(f);
	}
	if (flags & FLAG_DOLLARSIGN_AT_END) {
		return place_dollarsign(f);
	}
	if (flags & FLAG_SHOW_TABS) {
		return show_tabs(f);
	}
	if (flags & FLAG_SUPPRESS_EMPTY_LINES) {
		return suppress_empty_lines(f);
	}
	
	while (fgets(line, sizeof(line), f) != NULL) 
		printf("%s", line);

	return 0;
}

int main(int argc, char *argv[]) {
	char *errmsg = "usage: cat [-b] [filename]\n";

	if (argc < 2) {
		printf("usage: %s [-b] [filename]\n", argv[0]);
		return -1;
	}

	int opt = 0;
	int active_flags = 0;

	while ((opt = getopt(argc, argv, flags)) > 0) {
		switch (opt) {
			case 'b': {
				active_flags |= FLAG_ENUMERATE_NONEMPTY_LINES;
				break;
			}
			case 'n': {
				if (active_flags & FLAG_ENUMERATE_NONEMPTY_LINES) break;
				active_flags |= FLAG_ENUMERATE_ALL_LINES;
				break;
			}
			case 'e':
			case 'E': {
				active_flags |= FLAG_DOLLARSIGN_AT_END;
				break;
			}
			case 's': {
				active_flags |= FLAG_SUPPRESS_EMPTY_LINES;
				break;
			}
			case 't':
			case 'T': {
				active_flags |= FLAG_SHOW_TABS;
				break;
			}
			case 'v':
			case 'u': 
			default: break;
		}
	}

	char *fname = argv[argc - 1];

	FILE *file = fopen(fname, "r");
	if (!file) {
		perror("fopen");
		return -1;
	}
	
	if (execute_cat(active_flags, file) < 0) {
		fprintf(stderr, "error:\n");
	}

	fclose(file);

	return 0;
}

