#include <stdio.h>

int f1(int a, int k) {
	int b = 0;
	for (int i = 0; i < k; i++) {
		if ((a & 1) == 1) {
			a = a >> 1;
			a += 0b10000000;
		} else {
			a = a >> 1;
		}
	}

	int ans = a;
	return ans < 0 ? ans*(-1) : ans;
}

int main() {

	int chis = 0;
	int sdvi = 0;

	printf("Введите число a: ");
	scanf("%d", &chis);
	printf("Введите число k: ");
	scanf("%d", &sdvi);
	printf("%d\n", f1(chis, sdvi));


	return 0;

}

