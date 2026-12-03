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

    for (int i = 0; i < n - 1; i++) {
        for(int j = 0; j < m - 1; j++) { //each tree
            if (arr[i][j] == '.') continue;

            for(int k = i + 1; k < n; k++) { //each on the same line
                if (arr[k][j] == '.') continue;
                int l = j + (k - i);
                if (arr[i][l] == '.') continue;

                if (arr[k][l] == '#') {
                    res++;
                } 

            }
        }
    }

    printf("%d\n", res);
    return 0;
}
