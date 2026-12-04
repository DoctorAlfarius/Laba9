#include <stdio.h>

void main() {
	int a = 0;
	printf("Введите число: ");
	scanf("%d", &a);
	int b = 65;
	int c = a/2 + a%2;
	int otstup = 0;
	for(int i = c; i > 0; i--) {
		for (int l = 0; l < otstup; l++) {
			printf(" ");
		}

		int g = 0;

		for(int j = 0; j < i; j++) {
			printf("%c", b+j+otstup);
			g = j;
		}
		for (int j = 1; j < i; j++) {
			printf("%c", b+g+otstup-j);
		}
		otstup++;
		printf("\n");
	}
	otstup -= 2;
	for(int i = 1; i < c; i++) {
		for (int l = 0; l < otstup; l++) {
			printf(" ");
		}

		int g = 0;

		for(int j = 0; j < i+1; j++) {
			printf("%c", b+j+otstup);
			g = j;
		}

		for (int j = 1; j < i+1; j++) {
			printf("%c", b+g+otstup-j);
		}

		otstup--;
		printf("\n");
	}


	printf("\n");


}
