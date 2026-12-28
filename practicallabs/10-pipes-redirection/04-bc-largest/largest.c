// SPDX-License-Identifier: BSD-3-Clause

/*
 * Find which of a list of formulas has the largest value, by having bc
 * compute them: one process, two pipes, a conversation.
 *
 *     ./largest
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define LINE_LEN	256

/* a() is the arc tangent, e() the exponential, s() the sine, l() the log. */
static const char *const formulas[] = {
	"2^16 - 1",
	"sqrt(2) * 50000",
	"4 * a(1) * 20000",
	"e(11)",
	"1000000 / 13",
	"17 * 23 * 191",
	"s(1) * 90000",
	"l(10) ^ 13",
};

#define FORMULAS	(sizeof(formulas) / sizeof(formulas[0]))

/*
 * Send the formulas to bc, one at a time, and read the result of each
 * before the next one is sent.
 *
 * Returns the index of the formula with the largest result, or -1.
 */
static int ask_all(FILE *to_bc, FILE *from_bc)
{
	char line[LINE_LEN];
	double result;
	double max = 0;
	int largest = -1;
	size_t i;

	for (i = 0; i < FORMULAS; i++) {
		/*
		 * The formula is in the buffer of `to_bc` after fprintf(),
		 * and in the pipe only after fflush().  bc cannot answer a
		 * line that it has not received.
		 */
		if (fprintf(to_bc, "%s\n", formulas[i]) < 0 ||
		    fflush(to_bc) == EOF) {
			perror("writing to bc");
			return -1;
		}

		if (fgets(line, sizeof(line), from_bc) == NULL) {
			fprintf(stderr, "no answer from bc for: %s\n",
				formulas[i]);
			return -1;
		}

		result = strtod(line, NULL);
		printf("%-20s = %.4f\n", formulas[i], result);

		if (largest < 0 || result > max) {
			max = result;
			largest = i;
		}
	}

	return largest;
}

int main(void)
{
	int to_bc[2];
	int from_bc[2];
	pid_t pid;
	FILE *out = NULL;
	FILE *in = NULL;
	int largest;

	/*
	 * TODO 1: create two pipes. A pipe carries data one way, so you need
	 * one for the formulas (to bc) and one for the results (from bc).
	 */
	if (pipe(to_bc) < 0) {
		perror("pipe");
		return -1;
	}
	if (pipe(from_bc) < 0) {
		perror("pipe");
		close(to_bc[0]);
		close(to_bc[1]);
		return -1;
	}
	/* TODO 2: create a child with fork(). */
	pid = fork();
	/*
	 * TODO 3: in the child:
	 *   - make the read end of the first pipe the standard input;
	 *   - make the write end of the second pipe the standard output;
	 *   - close all four pipe descriptors: bc uses only 0 and 1;
	 *   - run bc: execlp("bc", "bc", "-l", (char *) NULL);
	 *   - if execlp() returns, print a message and call _exit(127).
	 */
	if (pid == 0) {
		if (dup2(to_bc[0], STDIN_FILENO) < 0 || dup2(from_bc[1], STDOUT_FILENO) < 0) {
			perror("dup2");
			_exit(127);
		}
		close(to_bc[0]);
		close(to_bc[1]);
		close(from_bc[0]);
		close(from_bc[1]);
		execlp("bc", "bc", "-l", (char *) NULL);
		perror("bc");
		_exit(127);
	}
	/*
	 * TODO 4: in the parent:
	 *   - close the two ends that the child uses;
	 *   - turn the two ends you keep into FILEs, with fdopen():
	 *     `out` to write the formulas ("w"), `in` to read the results
	 *     ("r").
	 */
	close(to_bc[0]);
	close(from_bc[1]);
	out = fdopen(to_bc[1], "w");
	in = fdopen(from_bc[0], "r");
	if (out == NULL || in == NULL) {
		fprintf(stderr, "the pipes to bc are not there yet\n");
		return -1;
	}

	largest = ask_all(out, in);

	/*
	 * TODO 5: close `out` and `in` with fclose(), then wait for the
	 * child with waitpid(). bc ends when its input is closed.
	 */
	fclose(out);
	fclose(in);
	if (waitpid(pid, NULL, 0) < 0) {
		perror("waitpid");
		return -1;
	}
	if (largest < 0)
		return -1;

	printf("the largest: %s\n", formulas[largest]);

	return 0;
}
