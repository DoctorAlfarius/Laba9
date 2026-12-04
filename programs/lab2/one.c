#include <stdio.h>

int main() {
	int n = 2;
	int a = 0;
	printf("Введите число: ");
	scanf("%d", &a);
	int flag = 0;
	while (a%n!=0){
		n++;
		if (n==a) {
			flag = 1;
			break;
		}
	}
	if (flag == 0) {
		printf("Наименьший делитель %d это %d\n", a, n);
	} else {
		printf("%d это простое число\n", a);
	}
}
