#include <dirent.h>
#include <grp.h>
#include <pwd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "flags.h"

extern int flags;

DIR *curr;
struct dirent *ent;
char *name;
size_t namesz;

static int count_digits(long n)
{
	int count = 0;
	while (n)
	{
		count++;
		n /= 10;
	}

	return count;
}

static int calc_alignment()
{
	struct stat status;
	struct dirent *entry;
	int max = 0, align;

	while ((entry = readdir(curr)) != NULL)
	{
		if (stat(entry->d_name, &status) < 0)
		{
			fprintf(stderr, "Could not get file permissions\n");
			return -1;
		}
		
		align = count_digits(status.st_size);

		if (align > max)
		{
			max = align;
		}
	}

	return max;
}

static void withflags(int max_align)
{
	curr = opendir(".");
	struct stat status;

	while ((ent = readdir(curr)) != NULL)
	{
		name = ent->d_name;
		namesz = strlen(name);

		if (stat(name, &status) < 0)
		{
			fprintf(stderr, "Could not get file permissions\n");
			return;
		}

		if (flags & FLAG_LONGFMT)
		{
			if ((flags & FLAG_ALL) == 0 &&
			    name[0] == '.')
			{
				continue;
			}


			mode_t mode       = status.st_mode;
			int nlinks        = status.st_nlink;
			uid_t uid         = status.st_uid;
			gid_t gid   	  = status.st_gid;
			off_t node_size   = status.st_size;
			long grp_bufsize  = sysconf(_SC_GETGR_R_SIZE_MAX);
			struct passwd *pw = getpwuid(uid);
			struct group grp;
			struct group *res;

			char *last_mod_time = ctime(&status.st_mtime);

			if (grp_bufsize == -1)
			{
				grp_bufsize = (long)pow(2, 14);
			}

			char *grp_namebuf = malloc((sizeof(char) * grp_bufsize) + 1);
			if (grp_namebuf == NULL)
			{
				perror("malloc");
				return;
			}

			int s = getgrgid_r(gid, &grp, grp_namebuf, grp_bufsize, &res);
			
			if (res == NULL)
			{
				fprintf(stderr, "Could not get group ID\n");
				free(grp_namebuf);
				return;
			}

			char modebuf[10];
			char type;

			if (S_ISREG(mode))
			{
				type = '-';
			}

			else if(S_ISDIR(mode))
			{
				type = 'd';
			}

			int i = 0;
			memset(modebuf, 0, sizeof(modebuf));
			
			modebuf[i++] = (mode & S_IRUSR) ? 'r' : '-';
			modebuf[i++] = (mode & S_IWUSR) ? 'w' : '-';
			modebuf[i++] = (mode & S_IXUSR) ? 'x' : '-';

			modebuf[i++] = (mode & S_IRGRP) ? 'r' : '-';
			modebuf[i++] = (mode & S_IWGRP) ? 'w' : '-';
			modebuf[i++] = (mode & S_IXGRP) ? 'x' : '-';

			modebuf[i++] = (mode & S_IROTH) ? 'r' : '-';
			modebuf[i++] = (mode & S_IWOTH) ? 'w' : '-';
			modebuf[i++] = (mode & S_IXOTH) ? 'x' : '-';
			
			// Calcular o tamanho dos digitos de 
			// node_size para poder saber a quanto alinhar
			printf("%c%s %d %s %s %*ld %.12s %s\n", 
			       type, 
			       modebuf, 
			       nlinks, 
			       pw->pw_name, 
			       grp.gr_name, 
			       max_align, 
			       node_size, 
			       last_mod_time + 4, 
			       name);

			free(grp_namebuf);
		}
	}
}

static void noflags()
{
	while ((ent = readdir(curr)) != NULL)
	{
		name   = ent->d_name;
		namesz = strlen(name);

		if (name[0] == '.')
		{
			continue;
		}

		write(1, name, namesz);
		write(1, "  ", 2);
	}

	write(1, "\n", 1);
}

int main(int argc, char **argv)
{
	const char *default_path = ".";

	curr = opendir(default_path);

	if (argc == 1)
	{
		noflags();
		return 0;
	}

	int max_align = calc_alignment();
	closedir(curr);

	curr = opendir(default_path);
	parse_flags(argc, argv);
	withflags(max_align);

	return 0;
}
