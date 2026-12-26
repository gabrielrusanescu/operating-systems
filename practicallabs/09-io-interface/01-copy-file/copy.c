// SPDX-License-Identifier: BSD-3-Clause

/*
 * Copy a file, with the functions of the C library: fopen(), fread(),
 * fwrite(), fclose().
 *
 *     ./copy <source> <destination>
 */

#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE	4096

int main(int argc, char *argv[])
{
	unsigned long long total = 0;

	if (argc != 3) {
		fprintf(stderr, "Usage: %s <source> <destination>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	/* TODO 1: open the source for reading. */
	FILE *in = fopen(argv[1], "rb");
    if (in == NULL) {
        perror(argv[1]);
        return 1;
    }
	/*
	 * TODO 2: open the destination for writing.  If this fails, the
	 * source is open, and should not stay so.
	 */
	FILE *out = fopen(argv[2], "wb");
	if (out == NULL) {
		perror(argv[2]);
		fclose(in);
		return 1;
	}

	/*
	 * TODO 3: copy, BUFFER_SIZE bytes at a time, and count in `total` the
	 * bytes that were copied.  A file is rarely a whole number of buffers.
	 */
	unsigned char buf[BUFFER_SIZE];
	size_t n;
	while ((n = fread(buf, 1, BUFFER_SIZE, in)) > 0) {
		if (fwrite(buf, 1, n, out) != n) {
			perror("fwrite");
			fclose(in);
			fclose(out);
			return 1;
		}
		total += n;
	}

	/* TODO 4: the loop has ended.  Why? */
	if (ferror(in)) {
		perror("fread");
		fclose(in);
		fclose(out);
		return 1;
	}

	/* TODO 5: close both files, and check what can still go wrong. */
	fclose(in);
	if (fclose(out) != 0) {
		perror("fclose");
		return 1;
	}

	printf("copied %llu bytes\n", total);

	return 0;
}
