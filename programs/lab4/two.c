#include <stdio.h>

int isKrat(int a) {
	return ((a & 15) == 0 ? 1 : 0);
}

int main() {

	int a = 0;
	printf("Введите число: ");
	scanf("%d", &a);
	if (isKrat(a)) {
		printf("Число %d кратно 16\n", a);
	} else {
		printf("Число %d не кратно 16\n", a);
	}

	return 0;
}
