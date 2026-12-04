#include <stdio.h>

int main() {
	int n = 0;
	int s = 1;
	printf("Введите чилсо: ");
	scanf("%d", &n);
	for (int i = 1; i <= n; i++){
		s = s * i;
	}
	printf("Факториал %d равен %d\n", n, s);
	
}
