#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ 1000
#define MAX_c 10

typedef struct {
    char id[MAX_c];
    int x;
    int y;
} point_t;

typedef struct {
    char id[MAX_c];
    char type;
    int a;
    int b;
    char c[MAX_c];
    char d[MAX_c];
} instr_t;

instr_t line_to_instr(char* line) {
    instr_t instr;
    int i = 0;

    for (; line[i] != ' '; i++) {
        instr.id[i] = line[i];
    }
    instr.id[i] = '\0';

    i += 4;

    if (line[i] == 'a') {
        instr.type = 'a';
        i += 3;
        sscanf(&(line[i]), "%d,%d", &(instr.a), &(instr.b));
        return instr;
    }
    else if (line[i] == 'b') {
        instr.type = 'b';
        while (line[i] != ' ') i++;
        i++;
        

        int j = 0;
        for (; line[i] != ' '; i++) {
            instr.c[j++] = line[i];
        }
        instr.c[j] = '\0';
        i++;

        while (line[i] != ' ') i++;
        i++;

        j = 0;
        for(; line[i] != '\n'; i++) {
            instr.d[j++] = line[i];
        }
        instr.d[j] = '\0';

        return instr;
    }
    else {
        instr.type = 'f'; 
        sscanf(&(line[i]), "%d,%d", &(instr.a), &(instr.b));

        while (line[i] != 'm') i++;
        i += 2;

        int j = 0;
        for (; line[i] != '\n'; i++) {
            instr.c[j++] = line[i];
        }
        instr.c[j] = '\0';

        return instr;
    }

}

int find_point(char** points, int n, char* id) {
    for (int i = 0; i < n; i++) {
        if (!strcmp(points[i], id)) {
            return i;
        }
    }
}

void get_eq(double** eq, int n_var, int n_eq, char** points, int n, instr_t instr) {

    int p, p1, p2;

    p = find_point(points, n, instr.id);

    switch (instr.type) {
        case 'a':
            eq[n_eq][p * 2] = 1;
            eq[n_eq][n_var] = instr.a;
            eq[n_eq+1][p * 2+1] = 1;
            eq[n_eq+1][n_var] = instr.b;
            break;
        case 'f':
            p1 = find_point(points, n, instr.c);

            eq[n_eq][p * 2] = 1;
            eq[n_eq][p1 * 2] = -1;
            eq[n_eq][n_var] = instr.a;
            eq[n_eq + 1][p * 2 + 1] = 1;
            eq[n_eq + 1][p1 * 2 + 1] = -1;
            eq[n_eq + 1][n_var] = instr.b;
            break;
        case 'b':
            p1 = find_point(points, n, instr.c);
            p2 = find_point(points, n, instr.d);

            eq[n_eq][p * 2] = 2;
            eq[n_eq][p1 * 2] = -1;
            eq[n_eq][p2 * 2] = -1;
            eq[n_eq][n_var] = 0;
            eq[n_eq + 1][p * 2 + 1] = 2;
            eq[n_eq + 1][p1 * 2 + 1] = -1;
            eq[n_eq + 1][p2 * 2 + 1] = -1;
            eq[n_eq + 1][n_var] = 0;
            break;
    }


}

int max_matrix(double** mat, int n, int m, int i1, int j) {
    double max = 0;
    int i_max = 0;

    double val;
    for (int i = i1; i < m; i++) {
        val = mat[i][j];
        if (val < 0) val = - val;
        if ( val > max) {
            max = val;
            i_max = i;
        }
    }

    return i_max;
}

void swap_line(double** eq, int n, int k, int r) {
    for (int i = 0; i <= n; i++) {
        double temp = eq[k][i];
        eq[k][i] = eq[r][i];
        eq[r][i] = temp;
    }
}

void sub_line(double** eq, int n, int k, int r, double coef) {
    for (int i = 0; i <= n; i++) {
        eq[k][i] -= eq[r][i] * coef;
    }
}


void solve_matrix(double** eq, int n, int m) {
    int r = -1;
    int k;
    double val;

    for (int j = 0; j < n; j++) {
        k = max_matrix(eq, n, m, r+1, j);
        val = eq[k][j];

        if (val != 0) {
            r++;
            for (int i = 0; i <= n; i++) {
                eq[k][i] /= val;
            }

            if (k != r) {
                swap_line(eq, n, k, r);
            }

            for (int i = 0; i < m; i++) {
                if ( i != r) {
                    sub_line(eq, n, i, r, eq[i][j]);
                }
            }
        }
    }
}

            
int add_points(char** points, int m, char* id) {
    for (int i = 0; i < m; i++) {
        if (!strcmp(points[i], id)) {
            return 0;
        }
    }

    points[m] = malloc(MAX_c * sizeof(char));
    strcpy(points[m], id);
    return 1;
}


int main() {
    instr_t* instr = malloc(MAX_ * sizeof(instr_t));
    int n = 0;

    char* temp = malloc(MAX_ * sizeof(char));

    while (fgets(temp, MAX_ * sizeof(char), stdin) != NULL) {
        instr[n++] = line_to_instr(temp);
    }

    char** points = malloc(MAX_ * MAX_c * sizeof(char));
    int m = 0;

    for (int i = 0; i < n; i++) {
        m += add_points(points, m, instr[i].id);
        if (instr[i].type == 'b') {
            m += add_points(points, m, instr[i].c);
            m += add_points(points, m, instr[i].d);
        }
        else if (instr[i].type == 'f') {
            m += add_points(points, m, instr[i].c);
        }
    }

    int X;
    for (int i = 0; i < m; i++) {
        if (strcmp(points[i], "X") == 0) {
            X = i;
        }
    }

    int n_var = m * 2;
    int n_eq = 0;

    double** eq = malloc(n_var * MAX_ * sizeof(double));

    for (int i = 0; i < n; i++) {
        eq[n_eq] = calloc(n_var + 1, sizeof(double));
        eq[n_eq + 1] = calloc(n_var + 1, sizeof(double));
        get_eq(eq, n_var, n_eq, points, m, instr[i]);
        n_eq += 2;
    }

    solve_matrix(eq, n_var, n_eq);

    int x, y;
    x=0; y=0;

    for (int i = 0; i < n; i++) {
        if ( eq[i][X * 2] == 1){
            x = eq[i][n_var];
        }
        if ( eq[i][X * 2 + 1] == 1) {
            y = eq[i][n_var];
        }
    }

    printf("%d,%d\n", x, y);

    return 0;
}
