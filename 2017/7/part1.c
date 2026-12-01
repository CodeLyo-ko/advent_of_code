#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_ 1500
#define MAX_STR 10

int main() {
    char** prog = malloc(MAX_ * MAX_STR * sizeof(char));
    int n_prog = 0;

    char** above = malloc(MAX_ * MAX_STR * sizeof(char));
    int n_above = 0;

    while (getchar() != EOF){
        fseek(stdin, -1, SEEK_CUR);
        prog[n_prog] = malloc(MAX_STR * sizeof(char));

        scanf("%s", prog[n_prog]);
        n_prog++;
        
        char c;
        while((c = getchar()) != '-' && c != '\n');
        if (c == '\n') continue;

        getchar(); getchar();

        while (c != '\n') {
            int k = 0;
            above[n_above] = malloc(MAX_STR * sizeof(char));
            while((c = getchar()) != ',' && c != '\n'){
                above[n_above][k++] = c;
            }
            above[n_above][k] = '\0';
            n_above++;
            if (c == ',') getchar();
        }
    }

    int found = 1;
    for (int i = 0; i < n_prog; i++) {
        for (int j = 0; j < n_above; j++) {
            if (!strcmp(prog[i], above[j])) {
                found = 0;
                break;
            }
        }
        if (found) {
            printf("%s\n", prog[i]);
            break;
        }
        found = 1;
    }


        

    return 0;
}
