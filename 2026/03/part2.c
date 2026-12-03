#include <stdlib.h>
#include <stdio.h>

#define MAX_ 1000

int main() {
    int** arr = malloc(MAX_ * MAX_ * sizeof(int));
    int n = 0;
    int m = 0;

    int curr;

    while ((curr = getchar()) != EOF) {
        arr[n] = malloc(MAX_ * sizeof(int));
        m = 0;
        arr[n][m++] = curr;
        while ((curr = getchar()) != '\n') {
            arr[n][m++] = curr;
        }
        n++;
    }

    int res = 0;

    for (int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) { //each tree
            if (arr[i][j] == '.') continue;

            for(int k = 0; k < n; k++) { 
                for (int l = 0; l < m; l++) {
                    if (k == i && l == j) continue;
                    if (arr[k][l] == '.') continue;

                    double x_m = (k + i) / 2.;
                    double y_m = (l + j) / 2.;
                    double x_diff = x_m - i;
                    double y_diff = y_m - j;
                    
                    double x1d, x2d, y1d, y2d;

                    
                    x1d = x_m + y_diff;
                    x2d = x_m - y_diff;
                    y1d = y_m - x_diff;
                    y2d = y_m + x_diff;

                    int x1, x2, y1, y2;
                    x1 = x1d;
                    x2 = x2d;
                    y1 = y1d;
                    y2 = y2d;

                    if (x1d != x1 || x2d != x2 || y1d != y1 || y2d != y2) continue;
                    
                    if (x1 < 0 || x1 >= n || x2 < 0 || x2 >= n || y1 < 0 || y1 >= m || y2 < 0 || y2 >= m) continue;

                    if (arr[x1][y1] == '#' && arr[x2][y2] == '#') {
                        res++;
                    } 

                }
            }
        }
    }


    printf("%d\n", res / 4);
    return 0;
}
