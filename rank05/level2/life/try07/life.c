#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

struct game {
    int w;
    int h;
    int it;
    char **g;
};

void free_g(char ** g, int n)
{
    for (int i = 0; i < n; i++)
        free(g[i]);
    free(g);
}

int count_v(struct game *g, int row, int col)
{
    int res = 0;
    for (int i = -1; i <= 1; i++)
    {
        for (int j = -1; j <= 1; j++)
        {
            if (i == 0 && j == 0)
                continue;
            if (row + i < 0 || col + j < 0 || row + i >= g->h || col + j >= g->w )
                continue;
            if (g->g[row + i][col + j] == 'O')
                res++;
        }
    }
    return res;
}


int main(int argc, char **argv)
{
    if (argc != 4)
        return 1;
    
    struct game g;
    g.w = atoi(argv[1]);
    g.h = atoi(argv[2]);
    g.it = atoi(argv[3]);
    g.g = malloc(g.h * sizeof(char **));
    if (!g.g)
        return 1;
    for (int i = 0; i < g.h; i++)
    {
        g.g[i] = malloc(g.w * sizeof(char));
        if(!g.g[i])
        {
            free_g(g.g, i);
            return 1;
        }

        for (int j = 0; j < g.w; j++)
            g.g[i][j] = ' ';
    }

    char c;
    int row = 0;
    int col = 0;
    int drw = 0;
    while( read(0, &c, 1) == 1)
    {
        if (c == 'w' && row > 0)
            row--;
        if (c == 's' && row < g.h - 1)
            row++;
        if (c == 'a' && col > 0)
            col--;
        if (c == 'd' && col < g.w - 1)
            col++;
        if (c == 'x')
            drw = !drw;

        if (drw)
            g.g[row][col] = 'O';
    }

    char **grid = malloc(g.h * sizeof(char *));
    if (!grid)
    {
        free_g(g.g, g.h);
        return 1;
    }
    for (int i = 0; i < g.h; i++)
    {
        grid[i] = malloc(g.w * sizeof(char));
        if (!grid[i])
        {
            free_g(grid, i);
            free_g(g.g, g.h);
            return 1;
        }
    }

    for (int it = 0; it < g.it; it++)
    {
        for (int i = 0; i < g.h; i++)
        {
            for (int j = 0; j < g.w; j++)
            {
                int n = count_v(&g, i, j);
                if (g.g[i][j] == 'O' && (n == 2 || n == 3 ))
                    grid[i][j] = 'O';
                else if (g.g[i][j] == ' ' && n == 3)
                    grid[i][j] = 'O';
                else
                    grid[i][j] = ' ';
            }
        }

        for (int i = 0; i < g.h; i++)
        {
            for (int j = 0; j < g.w; j++)
                g.g[i][j] = grid[i][j];
        }
    }

    for (int i = 0; i < g.h; i++)
    {
        for (int j = 0; j < g.w; j++)
            putchar(g.g[i][j]);
        putchar('\n');
    }

    free_g(grid, g.h);
    free_g(g.g, g.h);
    return 0;
}