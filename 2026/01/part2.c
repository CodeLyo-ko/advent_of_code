#include <stdio.h>
#include <stdlib.h>

#define MAX_ 1000

int main() {
    int input;
    int* nb = calloc(MAX_, sizeof(int));

    while(scanf("%d", &input) > 0) {
        nb[input]++;
    }

    int* min = calloc(3, sizeof(int));
    int* res = calloc(3, sizeof(int));

    for (int i = 0; i < MAX_; i++) {
        if (nb[i] == 0) {
            continue;
        }
        if (nb[i] < min[0] || min[0] == 0 ) {
            min[2] = min[1];
            min[1] = min[0];
            min[0] = nb[i];
            
            res[2] = res[1];
            res[1] = res[0];
            res[0] = i;
        }
        else if (nb[i] < min[1] || min[1] == 0) {
            min[2] = min[1];
            min[1] = nb[i];

            res[2] = res[1];
            res[1] = i;
        }
        else if (nb[i] < min[2] || min[2] == 0) {
            min[2] = nb[i];

            res[2] = i;
        }
    }

    printf ("%d", res[0] * res[1] * res[2]);
    return 0;
}
