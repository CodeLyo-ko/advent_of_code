#include <stdio.h>
#include <stdlib.h>

#define MAX_ 50

int n_instr(char* barcode, int n) {
    for (int k = 1; k <= n; k++) {
        int ok = 1;

        for (int m = 0; m < k; m++) {
            char c = '?';
            for (int i = m; i < n; i += k) {
                if (barcode[i] == '?') continue;
                if (c == '?') {
                    c = barcode[i];
                    continue;
                }

                if (c != barcode[i]) {
                    ok = 0;
                    break;
                }
            }
            if ( ok == 0) break;
        }
        if (ok) return k;
    }
}

int main() {
    char* barcode = malloc(MAX_ * sizeof(char));
    int n = 0;

    int res = 0;

    char c;
    while ((c = getchar()) != EOF){
        n = 0;
        barcode[n++] = c;
        while ((c = getchar()) != '\n') {
            barcode[n++] = c;
        }

        res += n_instr(barcode, n);
    }

    printf("%d\n", res);
    return 0;
}
