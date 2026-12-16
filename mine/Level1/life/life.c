#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

int main(int ac, char **av)
{
	// 1. check args
	if (ac != 4)
		return 1;
	
	// 2. parse args
	int width  = atoi(av[1]);
	int height = atoi(av[2]);
	int iter   = atoi(av[3]);

	// 3. validate
	if (height <= 0 || width <= 0 || iter < 0)
		return 1;
	
	// 4. init boards
	char board[height][width];
	char new_board[height][width];

	// 5. fill board with 0
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
			board[i][j] = 0;
	}

	// 6. read input -> draw on board
	char c;
	bool pen = false;
	int  x   = 0;
	int  y   = 0;
	while (read(STDIN_FILENO, &c, 1))
	{
		// 6.1 move cursor
		if (c == 'w' && y > 0)
			y--;
		else if (c == 's' && y < (height - 1))
			y++;
		else if (c == 'a' && x > 0)
			x--;
		else if (c == 'd' && x < (width - 1))
			x++;
		// 6.2 toggle pen
		else if (c == 'x')
			pen = !pen;
		
		// 6.3 if pen -> mark cell alive
		if (pen)
			board[y][x] = 1;
	}

	// 7. run game of life iterations
	for (int i = 0; i < iter; i++)
	{
		for (int y = 0; y < height; y++)
		{
			for (int x = 0; x < width; x++)
			{
				// 7.1 count alive neighbours
				int density = 0;
				for (int yy = -1; yy <= 1; yy++)
				{
					for (int xx = -1; xx <= 1; xx++)
					{
						if ((xx || yy) && (x + xx) >= 0 && (x + xx) < width &&
							(y + yy) >= 0 && (y + yy) < height)
							density = density + board[y + yy][x + xx];
					}
				}
				// 7.2 apply rules
				if (board[y][x] == 1 && (density == 2 || density == 3))
					new_board[y][x] = 1;
				else if (board[y][x] == 0 && density == 3)
					new_board[y][x] = 1;
				else
					new_board[y][x] = 0;
			}
		}
		
		// 7.3 copy new_board -> board
		for (int rows = 0; rows < height; rows++)
		{
			for (int cols = 0; cols < width; cols++)
				board[rows][cols] = new_board[rows][cols];
		}
	}

	// 8. print result
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			if (board[i][j] == 1)
				putchar('O');
			else
				putchar(' ');
		}
		putchar('\n');
	}

	return 0;
}