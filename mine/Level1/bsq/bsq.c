#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* ========== STRUCT ========== */
typedef struct s_bsq
{
    //info
    int  n_lines;
    char empty;
    char obstacle;
    char full;

    //map
    char **grid;
    int  height;
    int  width;

    //square
    int  size;
    int  i;
    int  j;
} t_bsq;

/* ========== UTILS ========== */

// allocates and returns a substring of arr[start..start+len]
char *ft_substr(char *arr, int start, int len)
{
    char *str = (char *)malloc(len + 1);
    if (!str)
        return (NULL);
    int i = 0;
    int j = 0;
    while (arr[i])
    {
        if (i >= start && j < len)
        {
            str[j] = arr[i];
            j++;
        }
        i++;
    }
    str[j] = '\0';
    return (str);
}

// frees a NULL-terminated array of strings
void free_map(char **arr)
{
    int i = 0;
    if (arr)
    {
        while (arr[i] != NULL)
        {
            free(arr[i]);
            i++;
        }
        free(arr);
    }
}

// returns the minimum of three integers
int find_min(int n1, int n2, int n3)
{
    int min = n1;
    if (n2 < min)
        min = n2;
    if (n3 < min)
        min = n3;
    return (min);
}

/* ========== PARSING ========== */

// reads and validates the header line: n_lines + 3 unique printable chars
int loadElements(FILE *file, t_bsq *bsq)
{
    // 1. ret = fscanf
    //works also with "%d%c%c%c"
    int ret = fscanf(file, "%d %c %c %c",
        &(bsq->n_lines), &(bsq->empty), &(bsq->obstacle), &(bsq->full));
    // 2. if ret != 4 -> return -1
    if (ret != 4)
        return (-1);
    // 3. if n_lines <= 0 -> return -1
    if (bsq->n_lines <= 0)
        return (-1);
    // 4. differences
    if ((bsq->empty == bsq->obstacle) || (bsq->empty == bsq->full) || (bsq->obstacle == bsq->full))
        return (-1);
    // 5. < 32 > 126
    if ((bsq->empty < 32) || (bsq->empty > 126))
        return (-1);
    if ((bsq->obstacle < 32) || (bsq->obstacle > 126))
        return (-1);
    if ((bsq->full < 32) || (bsq->full > 126))
        return (-1);
    // 6. init map
    bsq->height = bsq->n_lines;
    bsq->width  = 0;
    // 7. init square
    bsq->size = 0;
    bsq->i    = 0;
    bsq->j    = 0;
    return (0);
}

// reads the map rows, validates characters and uniform width
int loadMap(FILE *file, t_bsq *bsq)
{
    //===PART 1===//
    // 1. allocate mem for grid
    bsq->height = bsq->n_lines;
    bsq->grid = (char **)malloc((bsq->height + 1) * sizeof(char *));
    if (!bsq->grid)
        return (-1);
    // 2. set grid to NULL
    for (int i = 0; i < bsq->height + 1; i++)
        bsq->grid[i] = NULL;
    // 3. create buffer
    char  *line = NULL;
    size_t len  = 0;
    // 4. skip header
    if (getline(&line, &len, file) == -1)
    {
        free(line);
        free_map(bsq->grid);
        return (-1);
    }

    //===PART 2===//
    for (int i = 0; i < bsq->height; i++)
    {
        // 1. get 1 line if read == -1 -> free
        int read = getline(&line, &len, file);
        if (read == -1)
        {
            free(line);
            free_map(bsq->grid);
            return (-1);
        }
        // 2. cut '\n'
        if (read > 0 && line[read - 1] == '\n')
            read--;
        else if (i != bsq->height - 1)
        {
            free(line);
            free_map(bsq->grid);
            return (-1);
        }
        // 3. save to grid without '\n'
        bsq->grid[i] = ft_substr(line, 0, read);
        if (!bsq->grid[i])
        {
            free(line);
            free_map(bsq->grid);
            return (-1);
        }

        // 4. validate chars(worked without it, but good to check)
        // for (int j = 0; j < read; j++)
        // {
        //     if (bsq->grid[i][j] != bsq->obstacle && bsq->grid[i][j] != bsq->empty)
        //     {
        //         free(line);
        //         free_map(bsq->grid);
        //         return (-1);
        //     }
        // }

        // 5. init width
        if (i == 0)
        {
            if (read <= 0)
            {
                free(line);
                free_map(bsq->grid);
                return (-1);
            }
            bsq->width = read;
        }
        else if (bsq->width != read)
        {
            free(line);
            free_map(bsq->grid);
            return (-1);
        }
    }
    free(line);
    return (0);
}

/* ========== ALGORITHM ========== */

// dynamic programming: finds top-left corner and size of the largest empty square
void find_big_map(t_bsq *bsq)
{
    // 1. create matrix
    int matrix[bsq->height][bsq->width];
    // 2. loop
    for (int i = 0; i < bsq->height; i++)
    {
        for (int j = 0; j < bsq->width; j++)
        {
            // 3. obstacle -> 0
            if (bsq->grid[i][j] == bsq->obstacle)
                matrix[i][j] = 0;
            // 4. board check -> 1
            else if (i == 0 || j == 0)
                matrix[i][j] = 1;
            // 5. find min + 1
            else
            {
                int min = find_min(matrix[i-1][j], matrix[i-1][j-1], matrix[i][j-1]);
                matrix[i][j] = min + 1;
            }
            // 6. save best
            if (matrix[i][j] > bsq->size)
            {
                bsq->size = matrix[i][j];
                bsq->i    = i - matrix[i][j] + 1;
                bsq->j    = j - matrix[i][j] + 1;
            }
        }
    }
}

/* ========== OUTPUT ========== */

// fills the best square with the 'full' character and prints the map
void print_filled_square(t_bsq *bsq)
{
    // 1. fill square with 'full'
    for (int i = bsq->i; i < bsq->i + bsq->size; i++)
        for (int j = bsq->j; j < bsq->j + bsq->size; j++)
            if (i < bsq->height && j < bsq->width)
                bsq->grid[i][j] = bsq->full;
    // 2. print map
    for (int i = 0; i < bsq->height; i++)
    {
        fprintf(stdout, "%s", bsq->grid[i]);
        fprintf(stdout, "\n");
    }
}

/* ========== EXECUTION ========== */

// runs the full pipeline on an open file descriptor
int execute_bsq(FILE *file)
{
    t_bsq bsq;

    if (loadElements(file, &bsq) == -1)
        return (-1);
    if (loadMap(file, &bsq) == -1)
        return (-1);
    find_big_map(&bsq);
    print_filled_square(&bsq);
    free_map(bsq.grid);
    return (0);
}

// opens a file by name, runs bsq, closes it
int convert_file_pointer(char *name)
{
    FILE *file = fopen(name, "r");
    if (!file)
        return (-1);
    int ret = execute_bsq(file);
    fclose(file);
    return (ret);
}

/* ========== MAIN ========== */

int main(int ac, char **av)
{
    // 1. no args -> stdin
    if (ac == 1)
    {
        if (execute_bsq(stdin) == -1)
            fprintf(stderr, "map error\n");
    }
    // 2. args -> each file
    else
    {
        for (int i = 1; i < ac; i++)
        {
            if (convert_file_pointer(av[i]) == -1)
                fprintf(stderr, "map error\n");
            if (i < ac - 1)
                fprintf(stdout, "\n");
        }
    }
    return (0);
}