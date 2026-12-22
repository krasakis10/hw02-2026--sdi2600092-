#include "rover.h"

#include <stdio.h>
#include <stdlib.h>

 int collect_recurse( int *grid, int n, int m, int i, int c) {
    
    int here=grid[i * m + c];

    if (i == n - 1 && c == m - 1) {
        return here;
    }
    
    if (i == n - 1) {
        return here + collect_recurse(grid, n, m, i, c + 1);
    }
    
    if (c == m - 1) {
        return here + collect_recurse(grid, n, m, i + 1, c);
    }
    
    int right = collect_recurse(grid, n, m, i, c + 1);
    int down = collect_recurse(grid, n, m, i + 1, c);

    if (right > down) {
        return here + right;
    } else {
        return here + down;
    }

}

    int solve_recurse( int *grid, int n, int m) {
        return collect_recurse(grid, n, m, 0, 0);
    }
