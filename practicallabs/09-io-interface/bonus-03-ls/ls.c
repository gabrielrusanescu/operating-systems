// SPDX-License-Identifier: BSD-3-Clause

/*
 * List a directory, like ls -la without the owner and the date: for every
 * entry its type and permissions, its size and its name.
 *
 *     ./ls [directory]
 *     ./ls /etc
 *
 * For now the program prints one line, about the directory itself.
 */

#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>

/* The length of "drwxr-xr-x", and room for the NUL after it. */
#define MODE_LEN	11

/*
 * The type and the nine permission bits, as ls writes them.
 *
 * TODO 1: only a directory is recognized, and no permission is looked at.
 * Give every type its letter, and every bit that is set its r, w or x.
 */
static void mode_string(mode_t mode, char *str)
{
	if (S_ISREG(mode))
		str[0] = '-';
	else if (S_ISDIR(mode))
		str[0] = 'd';
	else if (S_ISLNK(mode))
		str[0] = 'l';
	else if (S_ISCHR(mode))
		str[0] = 'c';
	else if (S_ISBLK(mode))
		str[0] = 'b';
	else if (S_ISFIFO(mode))
		str[0] = 'p';
	else if (S_ISSOCK(mode))
		str[0] = 's';
	else
		str[0] = '?';

	str[1] = (mode & S_IRUSR) ? 'r' : '-';
	str[2] = (mode & S_IWUSR) ? 'w' : '-';
	str[3] = (mode & S_IXUSR) ? 'x' : '-';
	str[4] = (mode & S_IRGRP) ? 'r' : '-';
	str[5] = (mode & S_IWGRP) ? 'w' : '-';
	str[6] = (mode & S_IXGRP) ? 'x' : '-';
	str[7] = (mode & S_IROTH) ? 'r' : '-';
	str[8] = (mode & S_IWOTH) ? 'w' : '-';
	str[9] = (mode & S_IXOTH) ? 'x' : '-';
	str[MODE_LEN - 1] = '\0';
}

int main(int argc, char *argv[])
{
	char mode[MODE_LEN];
	const char *dirname;
	struct stat st;
	struct dirent *ent;
	DIR *dir;
	if (argc > 2) {
		fprintf(stderr, "Usage: %s [directory]\n", argv[0]);
		exit(EXIT_FAILURE);
	}
	dirname = argc == 2 ? argv[1] : ".";

	/*
	 * TODO 2: open the directory and go through its entries, with
	 * opendir(), readdir() and closedir().  Print the name of each.
	 */
	dir = opendir(dirname);
	if (dir == NULL) {
		perror(dirname);
		return -1;
	}
	/*
	 * TODO 3: ask about every entry what is asked here about the
	 * directory, and print a line like this one for each.  An entry is a
	 * name inside the directory, and a symbolic link is an entry of its
	 * own, not the file it points to.
	 */
	 /*
	if (lstat(dirname, &st) < 0) {
		perror(dirname);
		return -1;
	}

	mode_string(st.st_mode, mode);
	printf("%s %10jd %s\n", mode, (intmax_t) st.st_size, dirname);
	*/
	while ((ent = readdir(dir)) != NULL) {
		char path[PATH_MAX];
		int n = snprintf(path, sizeof(path), "%s/%s", dirname, ent->d_name);

		if (n < 0 || (size_t)n >= sizeof(path)) {
			fprintf(stderr, "%s/%s: path prea lung\n", dirname, ent->d_name);
			continue;
		}
		if (lstat(path, &st) < 0) {
			perror(path);
			continue;
		}
		mode_string(st.st_mode, mode);
		printf("%s %10jd %s\n", mode, (intmax_t) st.st_size, ent->d_name);
	}
	closedir(dir);
	return 0;
}
