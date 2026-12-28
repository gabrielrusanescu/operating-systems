// SPDX-License-Identifier: BSD-3-Clause

/*
 * Copy the standard input to the standard output and to a file, like tee.
 *
 *     command | ./tee <file>
 */

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>


#define BLOCK_SIZE	4096

/*
 * TODO 2: write a function that writes all the bytes it is given:
 *
 *     static int write_all(int fd, const char *buf, size_t len)
 *
 * write() can write fewer bytes than you ask for, and returns how many it
 * wrote. Call write() in a loop until all `len` bytes are written. Return 0,
 * or -1 if a write() fails.
 */

static int write_all(int fd, const char *buf, size_t len){
	ssize_t n;
	while(len>0){
		n=write(fd,buf,len);
		if(n<0){
			return -1;
		}
		buf+=n;
		len-=n;
	}
	return 0;
}

int main(int argc, char *argv[])
{
	char buf[BLOCK_SIZE];
	ssize_t n;
	int fd;
	if (argc != 2) {
		fprintf(stderr, "Usage: %s <file>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	/*
	 * TODO 1: open the file argv[1] for writing, with open(). Create it
	 * if it does not exist, and empty it if it does. Check the result.
	 */
	 fd = open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	 if(fd<0){
		perror(argv[1]);
		return -1;
	 }

	/*
	 * TODO 3: read from the standard input (STDIN_FILENO) into a buffer
	 * of BLOCK_SIZE bytes, until read() returns 0. Write the bytes of
	 * every read() twice, with write_all(): to the standard output
	 * (STDOUT_FILENO) and to the file. Check for errors.
	 */
	 while ((n = read(STDIN_FILENO, buf, sizeof(buf))) > 0) {
                if (write_all(STDOUT_FILENO, buf, n) < 0) {
                        perror("write stdout");
                        close(fd);
                        return -1;
                }
                if (write_all(fd, buf, n) < 0) {
                        perror(argv[1]);
                        close(fd);
                        return -1;
                }
        }
        if (n < 0) {
                perror("read");
                close(fd);
                return -1;
        }
	/* TODO 4: close the file. */
	close(fd);
	//fprintf(stderr, "%s: nothing is copied yet\n", argv[1]);
	return 0;
	//return -1;
}
