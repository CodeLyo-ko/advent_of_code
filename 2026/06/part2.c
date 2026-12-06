#include <stdio.h>
#include <stdlib.h> 

#define MAX_ 3000

int main() {
    int** id = malloc(MAX_ * 4 * sizeof(int));
    int n = 0;
    int* m = calloc(MAX_, sizeof(int));

    int num, num2;

    while (scanf("%d", &num) == 1) {
        if (m[num] == 0) id[num] = malloc(4 * sizeof(int));
        if (num > n) n = num;

        while (getchar() != '\n') {
            scanf("%d", &num2);
            
            if (m[num2] == 0) id[num2] = malloc(4 * sizeof(int));
            if (num2 > n) n = num2;

            id[num][m[num]++] = num2;
            id[num2][m[num2]++] = num;
        }

    }

    int point;

    for(int i = 1; i <= n; i++) {
        if (m[i] == 2) {
            point = i;
            break;
        }
    }

    int** grid = malloc(MAX_ * MAX_ * sizeof(int));
    int k = 1;

    grid[0] = malloc(MAX_ * sizeof(int));
    grid[0][0] = point;

    do {
        for (int i = 0; i < m[point]; i++) {
            if (m[id[point][i]] < 4 && id[point][i] != grid[0][k-2]) {
                point = id[point][i];
                break;
            }
        }
        grid[0][k++] = point;

        if (m[point] == 2) break;
    } while (1);

    for (int i = 1; i < k; i++) {
        grid[i] = malloc(MAX_ * sizeof(int));
    }

    point = grid[0][0];
    

    for (int i = 0; i < m[point]; i++) {
        if (id[point][i] != grid[0][1]) {
            point = id[point][i];
            break;
        }
    }

    grid[1][0] = point;

    int x = 2;

    do {
        for (int i = 0; i < m[point]; i++) {
            if (m[id[point][i]] < 4 && id[point][i] != grid[x - 2][0]) {
                point = id[point][i];
                break;
            }
        }
        grid[x++][0] = point;

        if (m[point] == 2) break;
    } while (1);


    x = 1;

    while (x < k) {
        for (int y = 1; y < k; y++) {
            int p1 = grid[x][y - 1];
            int p2 = grid[x - 1][y];

            for (int i = 0; i < m[p1]; i++){
                for (int j = 0; j < m[p2]; j++) {
                    if (id[p1][i] == id[p2][j] && id[p1][i] != grid[x - 1][y - 1]) {
                        grid[x][y] = id[p1][i];
                        break;
                    }
                }
            }
        }
        x++;
    }


    for (int x = 0; x < k; x++) {
        for (int y = 0; y < k; y++) {
            if (grid[x][y] == 1) {
                printf("1: %d %d\n", x, y);
            }
            else if (grid[x][y] == 2) {
                printf("2: %d %d\n", x, y);
            }
            else if (grid[x][y] == 3) {
                printf("3: %d %d\n", x, y);
            }
            else if (grid[x][y] == 2026) {
                printf("2026: %d %d\n", x, y);
            }
        }
    }

    int** grid2 = malloc(MAX_ * MAX_ * sizeof(int));

    for (int i = 0; i < k; i++) {
        grid2[i] = malloc(MAX_ * sizeof(int));
    }

    for (int _ = 0; _ < 4; _++) {
        printf("\n");
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            grid2[i][j] = grid[k - j - 1][i];
        }
    }

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            grid[i][j] = grid2[i][j];
        }
    }

    for (int x = 0; x < k; x++) {
        for (int y = 0; y < k; y++) {
            if (grid[x][y] == 1) {
                printf("1: %d %d\n", x, y);
            }
            else if (grid[x][y] == 2) {
                printf("2: %d %d\n", x, y);
            }
            else if (grid[x][y] == 3) {
                printf("3: %d %d\n", x, y);
            }
            else if (grid[x][y] == 2026) {
                printf("2026: %d %d\n", x, y);
            }
        }
    }

    printf("\n");

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            grid2[i][j] = grid[i][k-j-1];
        }
    }

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            grid[i][j] = grid2[i][j];
        }
    }

    for (int x = 0; x < k; x++) {
        for (int y = 0; y < k; y++) {
            if (grid[x][y] == 1) {
                printf("1: %d %d\n", x, y);
            }
            else if (grid[x][y] == 2) {
                printf("2: %d %d\n", x, y);
            }
            else if (grid[x][y] == 3) {
                printf("3: %d %d\n", x, y);
            }
            else if (grid[x][y] == 2026) {
                printf("2026: %d %d\n", x, y);
            }
        }
    }

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            grid2[i][j] = grid[i][k-j-1];
        }
    }

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            grid[i][j] = grid2[i][j];
        }
    }

    }

    return 0;
}
