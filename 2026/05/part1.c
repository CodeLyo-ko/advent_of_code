#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ 10
#define MAX_2 1000

typedef struct {
    int a;
    int b;
    char type;
} button_t;

button_t char_to_button (char* input, int n) {
    button_t res;
    res.a = 0;
    res.b = 0;
    
    if (input[0] == '*') {
        res.type = '*';
        sscanf(input, "*%d", &(res.a));
    }
    else if (input[0] == '/') {
        res.type = '/';
        sscanf(input, "/%d", &(res.a));
    }
    else if (input[0] == 'o') {
        res.type = 'o';
    }
    else if (input[0] == 'b') {
        res.type = 'b';
    }
    else if (sscanf(input, "%d->%d", &(res.a), &(res.b)) == 2) {
        res.type = '>';
    }
    else {
        res.type = ' ';
    }

    return res;
}

int in_arr(int* arr, int n, int a) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == a) return 1;
    }
    return 0;
}

void int_to_arr(int a, int* arr, int* n) {
    if (a == 0) {
        arr[0] = 0;
        *n = 1;
        return;
    }

    while (a > 0) {
        arr[(*n)++] = a % 10;
        a /= 10;
    }
}

int arr_to_int(int* arr, int n) {
    int a = 0;
    for (int i = 0; i < n; i++) {
        a += arr[i] * pow(10,i);
    }
    return a;
}

int append(int num, int a) {
    if (num == 0) return a;

    return num * 10 + a;
}

int mul(int num, int a) {
    return num * a;
}

int divide(int num, int a) {
    return num / a;
}

int rep(int num, int a, int b) {
    int* arr = malloc(MAX_ * sizeof(int));
    int n = 0;

    int_to_arr(num, arr, &n);
    
    for (int i = 0; i < n; i++) {
        if ( arr[i] == a) arr[i] = b;
    }

    num = arr_to_int(arr, n);

    free(arr);
    return num;
}

int oct(int num) {
    if (num == 0) return 0;

    int* arr = malloc(MAX_ * sizeof(int));
    int n = 0;

   while (num > 0) {
       arr[n++] = num % 8;
       num /= 8;
   }

   num = arr_to_int(arr, n);

   free(arr);
   return num;
}

int bksp(int num) {
    if (num == 0) return 0;

    return num / 10;
}

int press_button(button_t button, int num) {
    switch (button.type) {
        case ' ':
            num = append(num, button.a);
            break;
        case '*':
            num = mul(num, button.a);
            break;
        case '/':
            num = divide(num, button.a);
            break;
        case '>':
            num = rep(num, button.a, button.b);
            break;
        case 'o':
            num = oct(num);
            break;
        case 'b':
            num = bksp(num);
            break;
    }
    return num;
}



int main() {

    button_t* buttons = malloc(MAX_ * sizeof(button_t));
    int n = 0;

    char* temp = malloc(MAX_ * sizeof(char));
    int m = 0;

    char c;

    while ((c = getchar()) != '\n') {
        m = 0;
        while(c != '[') {
            c = getchar();
        }

        while ((c = getchar()) != ']') {
            temp[m++] = c;
        }

        buttons[n++] = char_to_button(temp, m);
    }

    free(temp);

    m = 0;
    int* numbers = malloc(MAX_2 * sizeof(int));
    int num1, num2, num3;

    for (int i = 0; i <= n; i++) {
        if (i == n) num1 = 0;
        else num1 = press_button(buttons[i], 0);

        for (int j = 0; j <= n; j++) {
            if (j == n) num2 = num1;
            else num2 = press_button(buttons[j], num1);

            for (int k = 0; k <= n; k++) {
                if (k == n) num3 = num2;
                else num3 = press_button(buttons[k], num2);
                
                if (!in_arr(numbers, m, num3)) {
                    numbers[m++] = num3;
                }
            }
        }
    }

    int res = 0;
    for (int i = 0; i <= m; i++) {
        res += numbers[i];
    }

    printf("%d\n", res);
                


    return 0;
}
