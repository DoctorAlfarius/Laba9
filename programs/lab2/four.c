#include <stdio.h>

int main() {

	int a = 0;
	printf("Введите число: ");
	scanf("%d", &a);

	int s = 0;

	for (int n = a, k = 0; n != 0; n = n/10) {
		k = n%10;
		if (k > s) {
			s = k;
		}
	}
	printf("Наибольшая цифра в числе %d это %d\n", a, s);


}
