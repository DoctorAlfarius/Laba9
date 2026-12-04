#include <stdio.h>

int main() {
	char t = 'a';
	float c = 0;

	printf("Введите температуру: ");
	scanf("%f %c", &c, &t);
	if (t == 'c' || t == 'C') {
		c = (c * 9/5) + 32;
		t = 'f';
		printf("Output: %.1f%c\n", c, t);
	} else if (t == 'f' || t == 'F'){
		c = (c - 32) * 5 / 9;
		t = 'c';
		printf("Output: %.1f%c\n", c, t);
	} else {
		printf("Ошибка\n");
	}

	return 0;
}
