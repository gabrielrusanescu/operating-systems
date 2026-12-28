// SPDX-License-Identifier: BSD-3-Clause

/*
 * Run a command that goes on when the terminal it was started from is
 * closed, like nohup.
 *
 *     ./nohup <command> [arguments]...
 *
 * If the standard output is a terminal, it is redirected to nohup.out.
 */

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#define OUTPUT	"nohup.out"

int main(int argc, char *argv[])
{
	int fd;
	if (argc < 2) {
		fprintf(stderr, "Usage: %s <command> [arguments]...\n",
			argv[0]);
		exit(EXIT_FAILURE);
	}

	/*
	 * TODO 1: if the standard output is a terminal (isatty()), open the
	 * file OUTPUT for appending, creating it if needed, and make it the
	 * standard output with dup2(). Print a message on the standard error
	 * that says where the output goes. If the standard output is not a
	 * terminal, leave it as it is.
	 */

	if (isatty(STDOUT_FILENO)) {
		fd = open(OUTPUT, O_WRONLY | O_CREAT | O_APPEND, 0644);
		if (fd < 0) {
			perror(OUTPUT);
			return 127;
		}
		if (dup2(fd, STDOUT_FILENO) < 0) {
			perror("dup2");
			return 127;
		}
		close(fd);
		fprintf(stderr, "%s, %s", argv[0], OUTPUT);
	}

	/*
	 * TODO 2: if the standard error is a terminal, make it a copy of the
	 * standard output, with dup2().
	 */
	if (isatty(STDERR_FILENO) && dup2(STDOUT_FILENO, STDERR_FILENO) < 0) {
		perror("dup2");
		return 127;
	}

	/* TODO 3: ignore SIGHUP: signal(SIGHUP, SIG_IGN). */
	signal(SIGHUP, SIG_IGN);
	/*
	 * TODO 4: run the command with execvp(), without fork(): the command
	 * is argv[1] and its argument array starts at argv + 1. If execvp()
	 * returns, print a message and return 127.
	 */

	execvp(argv[1], argv + 1);
	perror(argv[1]);
	return 127;
}
