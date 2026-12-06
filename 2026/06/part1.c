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

    int step;

    for(int i = 1; i < n; i++) {
        if (m[i] == 2) {
            step = i;
            break;
        }
    }

    int* diag = malloc(MAX_ * sizeof(int));
    int k = 1;

    diag[0] = step;

    int next1, next2;

    next1 = id[step][0];
    next2 = id[step][1];

    do {
        int ok = 0;
        for (int i = 0; i < m[next1]; i++) {
            for (int j = 0; j < m[next2]; j++) {
                if (id[next1][i] == id[next2][j] && id[next1][i] != step) {
                    step = id[next1][i];
                    ok = 1;
                    break;
                }
            }
            if (ok) break;
        }

        diag[k++] = step;

        if (m[step] < 3) break;

        int temp1, temp2;

        for (int i = 0; i < m[step]; i++) {
            if (id[step][i] != next1 && id[step][i] != next2) {
                temp1 = i;
                break;
            }
        }

        for (int i = temp1 + 1; i < m[step]; i++) {
            if (id[step][i] != next1 && id[step][i] != next2) {
                temp2 = i;
                break;
            }
        }

        next1 = id[step][temp1];
        next2 = id[step][temp2];

    } while (m[step] != 2);


    printf("%d\n", diag[k/2]);

    return 0;
}
