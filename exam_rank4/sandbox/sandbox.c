/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sandbox.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisaev <aisaev@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 11:58:26 by aisaev            #+#    #+#             */
/*   Updated: 2025/09/20 12:09:37 by aisaev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <signal.h>
#include <errno.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <string.h>

void alarm_handler(int sig)
{
	(void)sig;
}


int sandbox(void (*f)(void), unsigned int timeout, bool verbose)
{
	struct sigaction sa;
	pid_t pid;
	int status;

	pid = fork();
	if (pid == -1)
		return -1;

	sa.sa_handler = alarm_handler;
	sa.sa_flags = 0;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGALRM, &sa, NULL);

	if (pid == 0)
	{
		f();
		exit(0);
	}

	alarm(timeout);
	if (waitpid(pid, &status, 0) == -1)
	{
		if (errno == EINTR)
		{
			kill(pid, SIGKILL);
			waitpid(pid, NULL, 0);
			if (verbose)
				printf("Bad function: timed out after %u seconds\n", timeout);
			return 0;
		}
		return -1;
	}
	alarm(0);

	if (WIFEXITED(status))
	{
		if (WEXITSTATUS(status) == 0)
		{
			if (verbose)
				printf("Nice function!\n");
			return 1;
		}
		else
		{
			if (verbose)
				printf("Bad function: exited with code %d\n", WEXITSTATUS(status));
			return 0;
		}
	}
	if (WIFSIGNALED(status))
	{
		int sig = WTERMSIG(status);
		if (verbose)
			printf("Bad function: %s\n", strsignal(sig));
		return 0;
	}
	return -1;
}

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void nice_func(void)
{
    printf("Hello from nice function!\n");
    // завершится с exit(0) автоматически
}

void bad_exit(void)
{
    printf("Exiting with 42...\n");
    exit(42);
}

void bad_segfault(void)
{
    printf("Crashing with segfault...\n");
    int *p = NULL;
    *p = 123; // boom 💥
}

void bad_timeout(void)
{
    printf("Infinite loop...\n");
    while (1) ; // никогда не завершится
}

int main(void)
{
    printf("=== Nice ===\n");
    printf("Return: %d\n\n", sandbox(nice_func, 2, true));

    printf("=== Exit(42) ===\n");
    printf("Return: %d\n\n", sandbox(bad_exit, 2, true));

    printf("=== Segfault ===\n");
    printf("Return: %d\n\n", sandbox(bad_segfault, 2, true));

    printf("=== Timeout ===\n");
    printf("Return: %d\n\n", sandbox(bad_timeout, 2, true));

    return 0;
}

