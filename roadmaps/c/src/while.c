#include <stdio.h>
#include <stdlib.h>

int main() {
    int x = 0;

    while (x <= 9099999999999999) {
        printf("x=%d\n", x);
        x++;
    }

    return 0;
}
