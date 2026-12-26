// SPDX-License-Identifier: BSD-3-Clause

/*
 * Ask for a new password twice, as passwd does, and say whether the two
 * are the same.  What is typed is not to be shown: for now, it is.
 *
 *     ./password
 */

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

#define PASSWORD_LEN	128

/*
 * Print the prompt and read one line from the standard input into
 * `password`, without its newline.
 * Returns 0 on success, -1 if there was nothing to read.
 */
static int read_password(const char *prompt, char *password, size_t size)
{
	char *p = getpass(prompt);
	if (p == NULL)
		return -1;
	strncpy(password, p, size - 1);
	password[size - 1] = '\0';
	return 0;
}

int main(void)
{
	char first[PASSWORD_LEN], second[PASSWORD_LEN];

	if (read_password("New password: ", first, sizeof(first)) < 0 ||
	    read_password("Retype new password: ", second, sizeof(second)) < 0) {
		fprintf(stderr, "no password was given\n");
		return -1;
	}

	if (strcmp(first, second) != 0) {
		printf("Sorry, the passwords do not match.\n");
		return 1;
	}

	printf("The passwords match: %zu characters.\n", strlen(first));

	return 0;
}
