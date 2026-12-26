// SPDX-License-Identifier: BSD-3-Clause

/*
 * Print the lines of a file last to first, like tac: find out how large the
 * file is, read all of it, and walk it backwards.
 *
 *     ./tac <file>
 */

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
	if (argc != 2) {
		fprintf(stderr, "Usage: %s <file>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	/* TODO 1: open the file, with fopen(). */
	FILE *fp = fopen(argv[1], "rb");
	if (!fp) {
		perror("fopen");
		exit(EXIT_FAILURE);
	}
	/*
	 * TODO 2: find out the size of the file, with fseek() and ftell(),
	 * and leave the file pointer where reading has to start.
	 */
	if (fseek(fp, 0, SEEK_END) != 0) {
		perror("fseek");
		fclose(fp);
		exit(EXIT_FAILURE);
	}
	long size = ftell(fp);
	if (size < 0) {
		perror("ftell");
		fclose(fp);
		exit(EXIT_FAILURE);
	}
	rewind(fp);
	/*
	 * TODO 3: get a buffer of that size and read the whole file into it.
	 * Decide what an empty file means for the two calls.
	 */
	char *buf = NULL;
	if (size > 0) {
		buf = malloc((size_t)size);
		if (!buf) {
			perror("malloc");
			fclose(fp);
			exit(EXIT_FAILURE);
		}
		size_t nread = fread(buf, 1, (size_t)size, fp);
		if (nread != (size_t)size) {
			perror("fread");
			free(buf);
			fclose(fp);
			exit(EXIT_FAILURE);
		}
	}
	/*
	 * TODO 4: walk the buffer backwards and write every line to the
	 * standard output, with fwrite(): the last line first.  A line is not
	 * a string: nothing ends it with a NUL.
	 */
	if (size > 0) {
		long end = size;
		for (long i = size - 1; i >= 0; i--) {
			if (buf[i] == '\n') {
				long start = i + 1;
				if (end > start) {
					fwrite(buf + start, 1, (size_t)(end - start), stdout);
				}
				end = i + 1;
			}
		}
		if (end > 0) {
			fwrite(buf, 1, (size_t)end, stdout);
		}
	}
	/* TODO 5: release what the program holds: the buffer, the file. */
	free(buf);
	fclose(fp);
	return 0;
}
