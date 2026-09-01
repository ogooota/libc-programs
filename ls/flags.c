#include <unistd.h>

#include <stdio.h>

#include "flags.h"


const char *flag_opts = "al";

int flags;

const char *flaglabel[] = {
	[FLAG_ALL]     = "ALL",
	[FLAG_LONGFMT] = "LONG FORMATTING",
};

static void 
show_flags()
{
	for (int i = flags; i != 0; i &= i - 1)
	{
		int bit = i & -i;
		printf("%s\n", flaglabel[bit]);
	}
}

int parse_flags(int argc, char **argv)
{
	int opt;
	while ((opt = getopt(argc, argv, flag_opts)) > 0)
	{
		if (opt == '?')
		{
			fprintf(stderr, "Unknown flag: %c\n", opt);
			return -1;
		}
		if (opt == ':')
		{
			fprintf(stderr, "Missing argument\n");
			return -1;
		}

		switch (opt)
		{
		case 'a':
			flags |= FLAG_ALL;
			break;
		case 'l':
			flags |= FLAG_LONGFMT;
			break;
		default:
			break;
		}
	}

	return 0;
}
