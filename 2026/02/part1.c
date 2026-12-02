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
    int cur = 0;
    int step = 0;

    int instr;

    while ((instr = getchar()) != '\n') {
        instr = waypoint_to_int(instr);
        if (instr == cur) {
            step += n_way;
        }
        else if (instr < cur) {
            step += n_way - cur + instr;
        }
        else {
            step += instr - cur;
        }
        cur = instr;
    }

    printf("%d\n", step);

    return 0;
}
