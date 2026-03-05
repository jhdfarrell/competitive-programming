#include <cstdio>
#define reg register

int main() {
    reg int n;
    scanf("%d", &n);
    for (reg int i = 1; i <= n; ++i) {
        printf("%d ", i);
        for (reg int j = 2; j <= i; ++j)
            printf("1 ");
        printf("\n");
    }
    return 0;
}