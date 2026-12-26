// SPDX-License-Identifier: BSD-3-Clause

/*
 * Copy a file, replacing every occurrence of one character with another,
 * like tr.  The input and the output may be the same file, under one name
 * or under two: the file is then changed where it lies.
 *
 *     ./tr <from> <to> <input> <output>
 *     ./tr a A input.txt output.txt
 *     ./tr a A notes.txt notes.txt
 */

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define BLOCK_SIZE	4096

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

/*
 * Are the two paths names of one file?  Returns 1 if they are, 0 if they
 * are not, or if the second does not exist yet, and -1 on an error.
 *
 * TODO 2: comparing the names is not an answer.  Ask the kernel about each
 * path, and compare what makes a file that file.
 */
static int same_file(const char *path_a, const char *path_b)
{
	struct stat sa, sb;
	if (stat(path_a, &sa) < 0)
		return -1;
	if (stat(path_b, &sb) < 0) {
		if (errno == ENOENT)
			return 0;
		return -1;
	}
	return (sa.st_dev == sb.st_dev && sa.st_ino == sb.st_ino) ? 1 : 0;
}

/*
 * Two files: a block in, changed, and out to the other file.
 * Returns 0 on success, -1 on an error.
 *
 * TODO 1: this is the program of the previous task.  Bring it here.
 */
static int translate_copy(const char *in_path, const char *out_path,
			  char from, char to)
{
	int in_fd, out_fd, rc = 0;
	char buf[BLOCK_SIZE];
	in_fd = open(in_path, O_RDONLY);
	if (in_fd < 0) {
		perror("open input");
		return -1;
	}
	out_fd = open(out_path, O_WRONLY | O_CREAT | O_TRUNC, 0600 | 006 | 060);
	if (out_fd < 0) {
		perror("open output");
		close(in_fd);
		return -1;
	}
	for (;;) {
		ssize_t n = read(in_fd, buf, sizeof(buf));
		if (n < 0) {
			perror("read");
			rc = -1;
			break;
		}
		if (n == 0)
			break;
		for (ssize_t i = 0; i < n; i++) {
			if (buf[i] == from)
				buf[i] = to;
		}
		if (write_all(out_fd, buf, (size_t)n) < 0) {
			perror("write");
			rc = -1;
			break;
		}
	}
	if (close(in_fd) < 0)
		rc = -1;
	if (close(out_fd) < 0)
		rc = -1;
	return rc;
}

/*
 * One file: a block in, changed, and out over the bytes it came from.
 * Returns 0 on success, -1 on an error.
 *
 * TODO 3: open the file once, in a way that allows both and destroys
 * nothing.  Reading and writing then share one file pointer.
 */
static int translate_in_place(const char *path, char from, char to)
{
	int fd, rc = 0;
	char buf[BLOCK_SIZE];
	fd = open(path, O_RDWR);
	if (fd < 0) {
		perror("open");
		return -1;
	}
	for (;;) {
		ssize_t n = read(fd, buf, sizeof(buf));
		if (n < 0) {
			perror("read");
			rc = -1;
			break;
		}
		if (n == 0)
			break;
		for (ssize_t i = 0; i < n; i++) {
			if (buf[i] == from)
				buf[i] = to;
		}
		if (lseek(fd, -(off_t)n, SEEK_CUR) < 0) {
			perror("lseek");
			rc = -1;
			break;
		}
		if (write_all(fd, buf, (size_t)n) < 0) {
			perror("write");
			rc = -1;
			break;
		}
	}
	if (close(fd) < 0)
		rc = -1;
	return rc;
}

int main(int argc, char *argv[])
{
	char from, to;
	int same;
	if (argc != 5 || strlen(argv[1]) != 1 || strlen(argv[2]) != 1) {
		fprintf(stderr, "Usage: %s <from> <to> <input> <output>\n", argv[0]);
		fprintf(stderr, "<from> and <to> are one character each\n");
		exit(EXIT_FAILURE);
	}
	from = argv[1][0];
	to = argv[2][0];

	/* Before any file is opened for writing. */
	same = same_file(argv[3], argv[4]);
	if (same < 0)
		return -1;

	if (same)
		return translate_in_place(argv[3], from, to);

	return translate_copy(argv[3], argv[4], from, to);
}
