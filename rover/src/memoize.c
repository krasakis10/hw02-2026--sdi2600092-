#include "rover.h"

#include <stdio.h>
#include <stdlib.h>

int collect_memo( int *grid, int *memo, int n, int m, int i, int c) {
   if (memo[i * m + c] != -1) {
       return memo[i * m + c];
   }

   int here = grid[i*m +c];

   int best_next= 0;
    if (i +1 < n && c + 1 < m) {
        int right = collect_memo(grid, memo, n, m, i, c + 1);
        int down = collect_memo(grid, memo, n, m, i + 1, c);
        if (right > down) {
            best_next = right;
        } else {
            best_next = down;
        }
    } else if (i + 1 < n) {
        best_next = collect_memo(grid, memo, n, m, i + 1, c);
    } else if (c + 1 < m) {
        best_next = collect_memo(grid, memo, n, m, i, c + 1);
    }

    memo[i * m + c] = here + best_next;
    return memo[i * m + c];
   
}
int solve_memoize (int *grid, int n, int m) {
    
    if (grid == NULL || n <= 0 || m <= 0) {
        return -1;
    }

    int total_size = n * m;
    int *memo = malloc((size_t)total_size * sizeof(int));
    
    if (memo == NULL) {
        return -1;
    }

    for (int i = 0; i < total_size; i++) {
        memo[i] = -1;
    }

    int total = collect_memo(grid, memo, n, m, 0, 0);
    
    int r = 0;
    int c = 0;
    int k = 0;

    printf("Path is: ");
    while (1) {
        k += grid[r * m + c];

        char x = '.';
        if (grid[r * m + c] == 1) {
            x = 'S';
        }


        printf("%c(%d,%d)/%d", x, r + 1, c + 1, k);

        if (r == n - 1 && c == m - 1) {
            break;
        }
        printf(" --> ");

        if (r == n - 1) {
            c++;
        } else if (c == m - 1) {
            r++;
        } else if (memo[(r + 1) * m + c] >= memo[r * m + (c + 1)]) {
            r++;
        } else {
            c++;
        }
    }
    printf("\n");
    printf("Picked up %d samples\n", total);

    free(memo);
    return total;


}