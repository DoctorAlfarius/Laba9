#include <stdio.h>

int main() {
	int a = 0;
	printf("Введите число: ");
	scanf("%d", &a);
	
	int s = 0;
	
	for (int n = a, k = 0; n != 0; n = n/10) {
		k = n % 10;
		s = s * 10 + k;
	}
	printf("Перевернутое число: %d\n", s);
}
