#include "input.h"
#include <stdio.h>

int get_user_input(int inf, int sup, char* msg) {
    int n;
    do {
        printf("%s : ", msg);
        scanf("%d", &n);

    }while (n < inf || n > sup);

    return n;
}
