#include <stdio.h>
#include <stdint.h>
#define S 32

int main() {
	unsigned long  n[7] = {
		((unsigned long)15 << S) | (unsigned int)3,
		((unsigned long)4 << S) | (unsigned int)9,
		((unsigned long)2 << S) | (unsigned int)9,
		((unsigned long)23 << S) | (unsigned int)2,
		((unsigned long)91 << S) | (unsigned int)-13,
		((unsigned long)-100 << S) | (unsigned int)53,
		((unsigned long)27 << S) | (unsigned int)-90
	};

	int size = sizeof(n)/sizeof(n[0]);
	int su = 0;
	int max = n[0]>>S;
	int ind = 0;
	for (int i = 0; i < size; i++) {
		printf("n[%d] = %d + %di\n", i, (int)(n[i]>>S), (int)(n[i]&0xFFFFFFFFUL));
		su += (int)(n[i]>>S)*(int)(n[i]>>S) + (int)(n[i]&0xFFFFFFFFUL)*(int)(n[i]&0xFFFFFFFFUL);
		if (max < (int)(n[i]>>S)) {
			max = (int)(n[i]>>S);
			ind = i;
		}
	}
		printf("Энергия сигнала: %d\n", su);
		printf("максимальный элемент: %d и его индекс %d\n", max, ind);
	return 0;
}
