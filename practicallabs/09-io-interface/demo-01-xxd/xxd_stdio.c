// SPDX-License-Identifier: BSD-3-Clause

/*
 * A hex dump of a file, written to another file, with the functions of the
 * C library: fopen(), fread(), fwrite(), fclose().
 *
 *     ./xxd_stdio <input> <output>
 */

#include <stdio.h>
#include <stdlib.h>

#include "hexline.h"

int main(int argc, char *argv[])
{
	if (argc != 3) {
		fprintf(stderr, "Usage: %s <input> <output>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	/*
	 * TODO 1: open the input file for reading and the output file for
	 * writing, with fopen().  Either can fail.
	 */
	FILE *in = fopen(argv[1], "rb");
	FILE *out = fopen(argv[2], "wb");
	if(!in || !out){
		perror("fopen");
		return -1;
	} 
	/*
	 * TODO 2: read the input BYTES_PER_LINE bytes at a time.  Turn each
	 * group of bytes into a line with format_line() and write the line to
	 * the output.  The last group of a file is usually a short one.
	 */
	unsigned char data[BYTES_PER_LINE];
	char line[LINE_LEN];
	size_t n, offset = 0;

	/*
	 * TODO 3: the loop stops at the end of the file, and it stops on an
	 * error.  Find out which of the two it was.
	 */
	while((n = fread(data, 1, BYTES_PER_LINE, in)) > 0){
		size_t len = format_line(line, offset, data, n);
		if(fwrite(line, 1, len, out)!=len){
			perror("fwrite");
			return -1;
		}
		offset += n;
	}
	if(ferror(in)){
		perror("fread");
		return -1;
	}
	/* TODO 4: close both files.  One of the two calls can still fail. */
	fclose(in);
	if(fclose(out)!=0){
		perror("fclose)");
		return -1;
	}
	return 0;
}
