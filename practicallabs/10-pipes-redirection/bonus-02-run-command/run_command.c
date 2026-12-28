// SPDX-License-Identifier: BSD-3-Clause

/*
 * popen(), without the shell: the command is an array of arguments, and
 * goes to execvp() as it is.
 */

#include <sys/types.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include "run_command.h"

int run_command(char *const argv[], const char *mode, pid_t *pid)
{
	int fds[2];
	int parent_end, child_end, child_fd;
	/*
	 * TODO 1: check `mode`: it is "r" or "w". Create a pipe.
	 *
	 * For "r", the caller reads: you return the read end, and the write
	 * end becomes the standard output of the command.
	 * For "w", the caller writes: you return the write end, and the read
	 * end becomes the standard input of the command.
	 */
	
	if (pipe(fds) < 0)
		return -1;

	if (strcmp(mode, "r") == 0) {
		parent_end = fds[0];
		child_end = fds[1];
		child_fd = STDOUT_FILENO;
	} else if (strcmp(mode, "w") == 0) {
		parent_end = fds[1];
		child_end = fds[0];
		child_fd = STDIN_FILENO;
	} else {
		return -1;
	}
	/* TODO 2: create a child with fork(), and store its ID in *pid. */
	*pid = fork();
	/*
	 * TODO 3: in the child: close the end that the caller keeps, put the
	 * other end on descriptor 0 or 1 with dup2(), close it, and run the
	 * command with execvp(argv[0], argv). If execvp() returns, print a
	 * message and call _exit(127).
	 */
	if (*pid == 0) {
		close(parent_end);
		dup2(child_end, child_fd);
		close(child_end);
		execvp(argv[0], argv);
		perror(argv[0]);
		_exit(127);
	}
	/*
	 * TODO 4: in the parent: close the end that the child uses, and
	 * return the other one.
	 */

	close(child_end);
	return parent_end;
}

int wait_command(int fd, pid_t pid)
{
	int status;
	/*
	 * TODO 5: close `fd`, then wait for the command with waitpid().
	 * Return its exit status, or 128 + the signal number if a signal
	 * ended it, or -1 if waitpid() failed.
	 */
	
	close(fd);
	if (waitpid(pid, &status, 0) < 0)
		return -1;
	if (WIFSIGNALED(status))
		return 128 + WTERMSIG(status);
	return WEXITSTATUS(status);
}
