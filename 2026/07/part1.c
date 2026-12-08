#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ 1000
#define MAX_c 10

typedef struct {
    char id[MAX_c];
    int n;
    int x;
    int y;
    char instr;
    int a;
    int b;
    char c[MAX_c];
    int c_n;
    char d[MAX_c];
    int d_n;
} point_t;

point_t line_to_point(char* line) {
    point_t point;
    point.n = 0;

    int i = 0;

    for (; line[i] != ' '; i++) {
        point.id[point.n++] = line[i];
    }
    point.id[point.n] = '\0';

    i += 4;

    point.x = -1;
    point.y = -1;

    if (line[i] == 'a') {
        point.instr = 'a';
        i += 3;
        sscanf(&(line[i]), "%d,%d", &(point.x), &(point.y));
        return point;
    }
    else if (line[i] == 'b') {
        point.instr = 'b';
        while (line[i] != ' ') i++;
        i++;
        
        point.c_n = 0;
        point.d_n = 0;

        for (; line[i] != ' '; i++) {
            point.c[point.c_n++] = line[i];
        }
        i++;

        while (line[i] != ' ') i++;
        i++;

        for(; line[i] != '\n'; i++) {
            point.d[point.d_n++] = line[i];
        }
        point.c[point.c_n] = '\0';
        point.d[point.d_n] = '\0';

        return point;
    }
    else {
        point.instr = 'f'; 
        sscanf(&(line[i]), "%d,%d", &(point.a), &(point.b));

        while (line[i] != 'm') i++;
        i += 2;

        point.c_n = 0;

        for (; line[i] != '\n'; i++) {
            point.c[point.c_n++] = line[i];
        }
        point.c[point.c_n] = '\0';

        return point;
    }

}

void coord(point_t* points, int n, int i) {
    point_t p = points[i];
    point_t p1, p2;

    if (p.x != -1) return;

    switch (p.instr) {
        case 'a': return;
        case 'b': 
                for (int j = 0; j < n; j++) {
                    if (!strcmp(points[j].id, p.c)) {
                        p1 = points[j];
                    }
                    else if (!strcmp(points[j].id, p.d)) {
                        p2 = points[j];
                    }
                }

                if (p1.x == -1 || p2.x == -1) return;

                points[i].x = (p1.x + p2.x) / 2;
                points[i].y = (p1.y + p2.y) / 2;
                return;
        case 'f':
                for (int j = 0; j < n; j++) {
                    if (!strcmp(points[j].id, p.c)) {
                        p1 = points[j];
                    }
                }

                if (p1.x == -1) return;

                points[i].x = p1.x + p.a;
                points[i].y = p1.y + p.b;
                return;
    }
}


int main() {
    point_t* points = malloc(MAX_ * sizeof(point_t));
    int n = 0;

    char* temp = malloc(MAX_ * sizeof(char));

    while (fgets(temp, MAX_ * sizeof(char), stdin) != NULL) {
        points[n++] = line_to_point(temp);
    }

    int shovel;
    for (int i = 0; i < n; i++) {
        if (strcmp(points[i].id, "SHOVEL") == 0) {
            shovel = i;
        }
    }

    while (points[shovel].x == -1) {
        for (int i = 0; i < n; i++) {
            coord(points, n, i);
        }
    }

    printf("%d,%d\n", points[shovel].x, points[shovel].y);
    return 0;
}
