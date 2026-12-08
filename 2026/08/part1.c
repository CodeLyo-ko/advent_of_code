#include <stdio.h>
#include <stdlib.h>

#define MAX_ 2000

int main () {
    char* string = malloc(MAX_ * sizeof(char));
    int n = 0;

    int start, length;


    while (getchar() != ' ');

    char c;
    while ((c = getchar()) != '\n') {
        string[n++] = c;
    }

    while (getchar() != ':');
    scanf(" %d\n", &start);
    while (getchar() != ':');
    scanf(" %d", &length);

    int i = 1;
    while (n < start + length) {
        for (int j = i + i - 1; j >= i; j--) {
            string[n++] = string[j-1];
        }
        i++;
    }

    for (int j = start - 1; j < start + length - 1; j++) {
        printf("%c", string[j]);
    }



    return 0;
}
