#include "lakes.h"

#include <stddef.h>

void explore_lake(char **map, int width, int height, struct p p_xy)
{
    int x = p_xy.i;
    int y = p_xy.j;
    if (x < 0 || x >= width || y < 0 || y >= height || map[y][x] != '.')
        return;

    map[y][x] = '#';
    p_xy.i = x + 1;
    explore_lake(map, width, height, p_xy);
    p_xy.i = x - 1;
    explore_lake(map, width, height, p_xy);
    p_xy.j = y + 1;
    p_xy.i = x;
    explore_lake(map, width, height, p_xy);
    p_xy.j = y - 1;
    explore_lake(map, width, height, p_xy);
}
int lakes(char **map, int width, int height)
{
    int lake_count = 0;
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            if (map[y][x] == '.')
            {
                struct p p_xy;
                p_xy.i = x;
                p_xy.j = y;
                explore_lake(map, width, height, p_xy);
                lake_count++;
            }
        }
    }

    return lake_count;
}
