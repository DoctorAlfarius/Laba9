#include <stdio.h>

int main() {

	float x = 0;
	float y = 0;

	printf("Введите x: ");
	scanf("%f", &x);
	printf("Введите y: ");
	scanf("%f", &y);
	if ((y + (x*x) <= 1) && (y > 0) && (y-x <= 1)) {
		printf("Точка x = %.2f y = %.2f лежит на фигуре\n", x, y);
	} else {
		printf("Точка x = %.2f y = %.2f не лежит на фигуре\n", x, y);
	}

	return 0;
}
