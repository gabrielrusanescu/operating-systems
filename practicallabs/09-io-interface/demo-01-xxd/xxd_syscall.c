// SPDX-License-Identifier: BSD-3-Clause

/*
 * A hex dump of a file, written to another file, with system calls: open(),
 * read(), write(), close().
 *
 *     ./xxd_syscall <input> <output>
 */

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#include "hexline.h"

int main(int argc, char *argv[])
{
	if (argc != 3) {
		fprintf(stderr, "Usage: %s <input> <output>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	/*
	 * TODO 1: open the input file for reading and the output file for
	 * writing, with open(). Use flags to specify the "mode" from fopen
	 * (see `man fopen` for equivalents).
	 */
	int fd1 = open(argv[1], O_RDONLY);
	int fd2 = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd1 < 0 || fd2 < 0) {
            perror("open");
            return 1;
        }

	/*
	 * TODO 2: the loop of xxd_stdio.c, with read() and write().  They
	 * return a number of bytes, and that number can be negative.
	 */
	unsigned char data[BYTES_PER_LINE];
    char line[LINE_LEN];
    size_t offset = 0;
    ssize_t n;
    
    while ((n = read(fd1, data, BYTES_PER_LINE)) > 0) {
        size_t len = format_line(line, offset, data, n);
        if (write(fd2, line, len) != (ssize_t)len) {
            perror("write");
            return 1;
        }
        offset += n;
    }
	/* TODO 3: was it the end of the file, or an error? */

	if(n<0){
		perror("read");
		return -1;
	}
	/* TODO 4: close both files. */
	close(fd1);
	close(fd2);
	return 0;
}
