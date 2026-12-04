#include <stdio.h>

int main() {
	int n = 0;
	printf("Введите число: ");
	scanf("%d", &n);
	int max = 0;
	for (int k = 0, m = 1; m <= n; k++, m = m*2) {
		max = k;
	}
	printf("наибольшая степень 2 из которой можно получить %d равна %d\n", n, max );

}
