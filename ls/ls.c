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

#define LONG_FORMAT "%c%s %d %s %s %*ld %.12s %s\n"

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
		n /= 10;
		count++;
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

static char *get_groupid_name(gid_t gid, struct group *out)
{
	struct group grp;
	struct group *res;

	long grp_bufsize  = sysconf(_SC_GETGR_R_SIZE_MAX);

	if (grp_bufsize == -1)
	{
		grp_bufsize = (long)pow(2, 14);
	}

	char *grp_namebuf = malloc((sizeof(char) * grp_bufsize) + 1);
	if (grp_namebuf == NULL)
	{
		perror("malloc");
		return NULL;
	}

	int s = getgrgid_r(gid, &grp, grp_namebuf, grp_bufsize, &res);
	
	if (res == NULL)
	{
		fprintf(stderr, "Could not get group ID\n");
	}

	return grp_namebuf;
}

static char get_mode_type(int mode)
{
	if (S_ISDIR(mode))
	{
		return 'd';
	}

	return '-';
}

static const int mode_flags[] = {
	S_IRUSR,
        S_IWUSR,
        S_IXUSR,

        S_IRGRP,
        S_IWGRP,
        S_IXGRP,
               
        S_IROTH,
        S_IWOTH,
        S_IXOTH
};

static const char rwx[3] = {
	'r', 'w', 'x'
};

static void modebuffer_fill(int mode, char *buf)
{
	/**
	 * Gostei da otimização. 
	 * A primeira versão comentada 
	 * é para quem não gosta de ler.
	 * Já a segunda, é para quem gosta 
	 * de ler um pouco demais.
	 */

	int rwxi;
	for (int i = 0; i < 9; i++)
	{
		rwxi = i % 3;
		if (mode & mode_flags[i])
		{
			buf[i] = rwx[rwxi];
		} 
		else 
		{
			buf[i] = '-';
		}
	}
	
	/**
	 * for (int i = 0; i < 9; i++)
	 * {                                                         
	 *	 buf[i] = (mode & mode_flags[i]) ? rwx[i % 3] : '-';      
	 * }                                                         
	 */

	/**
	 * Estratégia burra (respeitável):
	 
	 * buf[0] = (mode & S_IRUSR) ? 'r' : '-';
	 * buf[1] = (mode & S_IWUSR) ? 'w' : '-';
	 * buf[2] = (mode & S_IXUSR) ? 'x' : '-';
	 
	 * buf[3] = (mode & S_IRGRP) ? 'r' : '-';
	 * buf[4] = (mode & S_IWGRP) ? 'w' : '-';
	 * buf[5] = (mode & S_IXGRP) ? 'x' : '-';
	 
	 * buf[6] = (mode & S_IROTH) ? 'r' : '-';
	 * buf[7] = (mode & S_IWOTH) ? 'w' : '-';
	 * buf[8] = (mode & S_IXOTH) ? 'x' : '-';
	 */
}

static void withflags(int max_align)
{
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

		if (IS_SET(FLAG_ALL) && 
		    !IS_SET(FLAG_LONGFMT))
		{
			write(1, name, namesz);
			write(1, "  ", 2);
		}

		if (IS_SET(FLAG_LONGFMT))
		{
			if (!IS_SET(FLAG_ALL) &&
			    name[0] == '.')
			{
				continue;
			}

			char 	      *grp_namebuf;
			char 	      *last_mod_time;
			char 	       type; 
			char           modebuf[10];
			mode_t 	       mode;      
			int    	       nlinks;       
			uid_t          uid;        
			gid_t  	       gid;   	  
			off_t 	       node_size;  
			struct passwd *pw;
			struct group   grp;

			mode          = status.st_mode;
			nlinks        = status.st_nlink;
			uid           = status.st_uid;
			gid   	      = status.st_gid;
			node_size     = status.st_size;
			pw 	      = getpwuid(uid);
			last_mod_time = ctime(&status.st_mtime) + 4;
			grp_namebuf   = get_groupid_name(gid, &grp);
			type 	      = get_mode_type(mode);

			modebuffer_fill(mode, modebuf);

			// Calcular o tamanho dos digitos de 
			// node_size para poder saber a quanto alinhar
			printf(LONG_FORMAT, 
			       type, 
			       modebuf, 
			       nlinks, 
			       pw->pw_name, 
			       grp_namebuf, 
			       max_align, 
			       node_size, 
			       last_mod_time, 
			       name);

			free(grp_namebuf);
		}
	}

	if (!IS_SET(FLAG_LONGFMT))
	{
		write(1, "\n", 1);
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
