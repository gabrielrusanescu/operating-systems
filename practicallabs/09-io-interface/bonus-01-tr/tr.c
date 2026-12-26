// SPDX-License-Identifier: BSD-3-Clause

/*
 * Copy a file, replacing every occurrence of one character with another,
 * like tr, with system calls: open(), read(), write(), close().
 *
 *     ./tr <from> <to> <input> <output>
 *     ./tr a A input.txt output.txt
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define BLOCK_SIZE	4096

/*
 * TODO 3: write write_all(): write all `len` bytes at `buf`, however many
 * calls to write() that takes.  Returns 0 on success, -1 on an error.
 *
 *     static int write_all(int fd, const char *buf, size_t len)
 */

static int write_all(int fd, const char *buf, size_t len)
{
	size_t done = 0;
	while (done < len) {
		ssize_t n = write(fd, buf + done, len - done);
		if (n < 0)
			return -1;
		done += (size_t)n;
	}
	return 0;
}

int main(int argc, char *argv[])
{
	char from, to;

	if (argc != 5 || strlen(argv[1]) != 1 || strlen(argv[2]) != 1) {
		fprintf(stderr, "Usage: %s <from> <to> <input> <output>\n", argv[0]);
		fprintf(stderr, "<from> and <to> are one character each\n");
		exit(EXIT_FAILURE);
	}
	from = argv[1][0];
	to = argv[2][0];

	/* TODO 1: open the input for reading and the output for writing. */
	int in_fd = open(argv[3], O_RDONLY);
	if (in_fd < 0) {
		perror("open input");
		exit(EXIT_FAILURE);
	}
	int out_fd = open(argv[4], O_WRONLY | O_CREAT | O_TRUNC, 0600 | 0060 | 0006);
	if (out_fd < 0) {
		perror("open output");
		close(in_fd);
		exit(EXIT_FAILURE);
	}
	/*
	 * TODO 2: read the input a block at a time; in each block, replace
	 * every `from` with `to`; write the block to the output.
	 */
	//printf("'%c' is to become '%c': nothing is replaced yet\n", from, to);
	char buf[BLOCK_SIZE];
	for (;;) {
		ssize_t n = read(in_fd, buf, sizeof(buf));
		if (n < 0) {
			perror("read");
			close(in_fd);
			close(out_fd);
			exit(EXIT_FAILURE);
		}
		if (n == 0)
			break;
		for (ssize_t i = 0; i < n; i++) {
			if (buf[i] == from)
				buf[i] = to;
		}
		if (write_all(out_fd, buf, (size_t)n) < 0) {
			perror("write");
			close(in_fd);
			close(out_fd);
			exit(EXIT_FAILURE);
		}
	}

	/* TODO 4: close both files. */
	close(in_fd);
	close(out_fd);
	return 0;
}
