/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisaev <aisaev@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 10:31:15 by aisaev            #+#    #+#             */
/*   Updated: 2025/09/11 10:41:17 by aisaev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdio.h>

void print_solution(int *board, int n)
{
	for (int i = 0; i < n; i++)
	{
		if (i > 0)
			printf(" ");
		printf("%d", board[i]);
	}
	printf("\n");
}

int is_safe(int *board, int col, int row)
{
	for (int c = 0; c < col; c++)
	{
		int r = board[c];
		if (r == row || abs(r - row) == abs(c - col))
			return 0;
	}
	return 1;
}

void solve(int *board, int col, int n)
{
	if (col == n)
	{
		print_solution(board, n);
		return;
	}
	for (int row = 0; row < n; row++)
	{
		if (is_safe(board, col, row))
		{
			board[col] = row;
			solve(board, col + 1, n);
			board[col] = -1;
		}
	}
}

int main (int argc, char *argv[])
{
	if (argc != 2)
	{
		fprintf(stderr, "Usage: %s N\n", argv[0]);
		return 1;
	}
	int n = atoi(argv[1]);
	if (n <= 0)
		return 0;
	int *board = calloc(n, sizeof(int));
	if (!board)
		return 1;
	solve(board, 0, n);
	free(board);
	return 0;
}
