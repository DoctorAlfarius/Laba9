#include <stdio.h>
#include <ctype.h>

int skip_space(int end, char* text) {
	while (end >= 0 && isalpha(text[end]) == false) {
		end--;
	}
	return end;
}
int main() {

	char text[] = "one two three four";
	int nachalo;
	int end = sizeof(text)-1;

	while (end >= 0) {

		end = skip_space(end, text);

		if (end == 0) { break; }

		nachalo = end;

		while (nachalo >= 0 && isalpha(text[nachalo])) {
			nachalo--;
		}

		for (int i = nachalo + 1; i <= end; i++) {
			printf("%c", text[i]);
		}

		if (nachalo > 0) {
			printf(" ");
		}
		end = nachalo - 1;
	}
	printf("\n");

	return 0;
}
