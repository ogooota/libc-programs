#ifndef __LSFLAGS_H
#define __LSFLAGS_H

#include <stdint.h>

enum
{
	FLAG_ALL     = (1 << 0),
	FLAG_LONGFMT = (1 << 1),
};

#define IS_SET(flag) (flags & flag)

int parse_flags(int argc, char **argv);

#endif
