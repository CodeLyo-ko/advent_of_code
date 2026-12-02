#include <stdio.h>
#include <stdlib.h>

int waypoint_to_int(int way) {
    if (way == 'r') return 0;
    if (way == 'o') return 1;
    if (way == 'y') return 2;
    if (way == 'g') return 3;
    if (way == 'b') return 4;
    if (way == 'v') return 5;
}

int main() {
    int n_way = 6;
    int step = 0;
    int* colors = calloc(6, sizeof(int));

    int instr;


    while ((instr = getchar()) != '\n') {
        instr = waypoint_to_int(instr);
        colors[instr]++;
    }

    step += colors[0] * 6;
    int cur = 0;

    for (int i = 5; i > 0; i--) {
       if (colors[i] == 0) continue;
       step += ((i - cur) + n_way) % n_way;
       step += (colors[i] - 1) * 6;
       cur = i;
    }


    printf("%d\n", step);

    return 0;
}
