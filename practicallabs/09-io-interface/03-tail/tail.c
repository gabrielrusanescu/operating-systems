// SPDX-License-Identifier: BSD-3-Clause

/*
 * Print the last lines of a file, like tail -n: start at the end of the
 * file and read backwards, a block at a time, until enough newlines have
 * been seen; then print from there to the end.  Most of the file is never
 * read.
 *
 *     ./tail <lines> <file>
 *     ./tail 5 tail.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define BLOCK_SIZE	4096

/*
 * TODO 2: write find_start(): the offset in the file at which its last
 * `lines` lines start, or -1 on an error.
 *
 *     static off_t find_start(int fd, long lines)
 *
 * Find the end of the file with lseek().  Then go backwards from there, one
 * block of BLOCK_SIZE bytes at a time: move the file pointer to the start of
 * the block, read the block, look through it for newlines, last byte first.
 */

static off_t find_start(int fd, long lines)
{
	off_t end = lseek(fd, 0, SEEK_END);
	if (end < 0)
		return -1;
	if (lines == 0 || end == 0)
		return end;

	unsigned char buf[BLOCK_SIZE];
	long newlines = 0;
	off_t pos = end;

	while (pos > 0) {
		off_t start = pos > BLOCK_SIZE ? pos - BLOCK_SIZE : 0;
		size_t to_read = (size_t)(pos - start);

		if (lseek(fd, start, SEEK_SET) < 0)
			return -1;

		size_t done = 0;
		while (done < to_read) {
			ssize_t n = read(fd, buf + done, to_read - done);
			if (n < 0)
				return -1;
			if (n == 0)
				return -1;
			done += (size_t)n;
		}

		for (size_t i = to_read; i > 0; i--) {
			if (buf[i - 1] == '\n') {
				newlines++;
				if (newlines > lines)
					return start + (off_t)i;
			}
		}

		pos = start;
	}

	return 0;
}

int main(int argc, char *argv[])
{
	long lines;

	if (argc != 3) {
		fprintf(stderr, "Usage: %s <lines> <file>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	lines = atol(argv[1]);
	if (lines < 0) {
		fprintf(stderr, "the number of lines must not be negative\n");
		exit(EXIT_FAILURE);
	}

	/* TODO 1: open the file, with open(). */
	int fd = open(argv[2], O_RDONLY);
	if (fd < 0) {
		perror("open");
		exit(EXIT_FAILURE);
	}
	/* TODO 3: find where the last `lines` lines start. */
	off_t start = find_start(fd, lines);
	if (start < 0) {
		perror("find_start");
		close(fd);
		exit(EXIT_FAILURE);
	}
	/*
	 * TODO 4: write the file from there to its end to the standard
	 * output, with read() and write().  Think about where the search left
	 * the file pointer.
	 */
	if (lseek(fd, start, SEEK_SET) < 0) {
		perror("lseek");
		close(fd);
		exit(EXIT_FAILURE);
	}

	unsigned char buf[BLOCK_SIZE];
	for (;;) {
		ssize_t n = read(fd, buf, sizeof(buf));
		if (n < 0) {
			perror("read");
			close(fd);
			exit(EXIT_FAILURE);
		}
		if (n == 0)
			break;

		size_t written = 0;
		while (written < (size_t)n) {
			ssize_t w = write(STDOUT_FILENO, buf + written, (size_t)n - written);
			if (w < 0) {
				perror("write");
				close(fd);
				exit(EXIT_FAILURE);
			}
			written += (size_t)w;
		}
	}
	/* TODO 5: close the file. */
	if (close(fd) < 0) {
		perror("close");
		exit(EXIT_FAILURE);
	}
	return 0;
}
