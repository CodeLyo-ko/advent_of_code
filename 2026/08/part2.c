#include <stdio.h>
#include <stdlib.h>

#define MAX_ 100

long int get_N(long int index) {
    long int N = 0;
    while (index > 0) {
        N++;
        index -= N;
    }
    return N;
}


int main () {
    char* string = malloc(MAX_ * sizeof(char));
    int n = 0;

    long int start, length;


    while (getchar() != ' ');

    char c;
    while ((c = getchar()) != '\n') {
        string[n++] = c;
    }

    while (getchar() != ':');
    scanf(" %d\n", &start);
    while (getchar() != ':');
    scanf(" %d", &length);


    char* password = malloc(MAX_ * sizeof(char));

    start += 100000000000000;

    long int index, r1, N;

    for (int i = 0; i < length; i++) {
        index = i + start;
        while (index > n) {
            N = get_N(index - n);

            r1 = (N * (N - 1)) / 2;
            r1 += n;

            index = N + N - (index - r1);
        }
        password[i] = string[index - 1];
    }
    password[length] = '\0';

    printf("%s\n", password);


    return 0;
}
