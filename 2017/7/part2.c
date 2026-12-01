#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_ 1500
#define MAX_STR 10

typedef struct{
    char name[MAX_STR];
    int size;
    int n;
    int above[MAX_];
    int floor;
} prog_t;


int main() {
    prog_t* prog = malloc(MAX_ * sizeof(prog_t));
    int n_prog = 0;

    while (getchar() != EOF){
        fseek(stdin, -1, SEEK_CUR);
        scanf("%s", prog[n_prog].name);
        
        scanf(" (%d)", &(prog[n_prog].size));
        
        prog[n_prog].n = 0;
        prog[n_prog].floor = -1;
        n_prog++;

        while(getchar() != '\n');
    }

    fseek(stdin, 0, SEEK_SET);
    int n = 0;

    while (getchar() != EOF) {
        char c;
        while ((c = getchar()) != '-' && c != '\n');
        if (c == '\n') {
            n++;
            break;
        }

        getchar();getchar();

        char temp[MAX_STR];


    return 0;
}
