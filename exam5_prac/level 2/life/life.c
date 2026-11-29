#include <unistd.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

int main(int ac, char **av)
{
    if (ac != 4)
        return 1;
    
    int width = atoi(av[1]);
    int height = atoi(av[1]);
    int iter = atoi(av[1]);

    if (width <= 0 || height <= 0 || iter < 0)
        return 1;

    char board [height][width];
    char new_board [height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
            board[i][j] = 0;
    }

    char c;
    bool pen = false;
    int x = 0;
    int y = 0;

    while (read(STDIN_FILENO, &c, 1))
    {
        if (c == 'w' && y > 0)
            y--;
        else if (c == 's' && y < (height - 1))
            y++;
        else if (c == 'a' && x > 0)
            x--;
        else if (c == 'd' && x < (width - 1))
            x++;
        
        else if (c = 'x')
            pen = (!pen);

        if (pen = true)
            board[y][x] = 1;
    }

    for (int )
}