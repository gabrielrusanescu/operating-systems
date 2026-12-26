// SPDX-License-Identifier: BSD-3-Clause

/*
 * A hex dump of a file, written to another file, with both files mapped in
 * memory: open(), mmap(), memcpy(), munmap(), close().
 *
 *     ./xxd_mmap <input> <output>
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>

#include "hexline.h"

int main(int argc, char *argv[])
{
	if (argc != 3) {
		fprintf(stderr, "Usage: %s <input> <output>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	/*
	 * TODO 1: open both files, with open().  The output will be mapped
	 * for writing: check in `man 2 mmap` what that asks of the way it is
	 * opened.
	 */
	int fd1 = open(argv[1], O_RDONLY);
	int fd2 = open(argv[2], O_RDWR | O_CREAT | O_TRUNC, 0644);
	/*
	 * TODO 2: find out the size of the input, with fstat().  dump_size()
	 * says how large the dump of a file of that size is.
	 */
	struct stat s;
	fstat(fd1, &s);
	//loff_t size = s.st_size;
	size_t in_size = s.st_size;
    size_t out_size = dump_size(in_size);

	/*
	 * TODO 3: give the output file the size of the dump.  Writing to
	 * memory cannot make a file longer.
	 */

	ftruncate(fd2, out_size);
	if (in_size == 0) {
        close(fd1);
        close(fd2);
        return 0;
    }
	/*
	 * TODO 4: map the input, to be read, and the output, to be written,
	 * so that what is written to the memory ends up in the file.  mmap()
	 * refuses a length of 0: decide what the program does with an empty
	 * input.
	 */
	unsigned char *in = mmap(NULL, in_size, PROT_READ, MAP_PRIVATE, fd1, 0);
	unsigned char *out = mmap(NULL, out_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd2, 0);
	/*
	 * TODO 5: the loop, over two arrays: no call reads and no call
	 * writes.  format_line() takes its bytes straight from the input
	 * mapping, and memcpy() puts the line in the output mapping.
	 */
	//memcpy(faddr2, faddr1, size);
	char line[LINE_LEN];
    size_t off, out_off = 0;
    for (off = 0; off < in_size; off += BYTES_PER_LINE) {
        size_t chunk = in_size - off < BYTES_PER_LINE ? in_size - off :
        BYTES_PER_LINE;
        size_t len = format_line(line, off, in + off, chunk);
        memcpy(out + out_off, line, len);
        out_off += len;
    }

	/* TODO 6: unmap both, and close both. */
	munmap(in, in_size);
	munmap(out, out_size);
	close(fd1);
	close(fd2);
	return 0;
}
