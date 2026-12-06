#include <stdio.h>
#include "field.h"

#define MIN(a, b) (a < b ? a : b)

int main() {
	char* field;

	size_t width, height;
	size_t i, j, k, r;

	char c1, c2, c3, c4;

	unsigned int count = 0;

	if (readfield(&field, &width, &height) < 0) {
		printf("ERROR: Cannot read field\n");
		return 1;
	}

	for (i = 0; i < height; i++) {
		for (j = 0; j < width; j++) {
			for (k = 1; k <= MIN(i, j); k++) {
				for (r = 0; r < k; r++) {
					c1 = field[width * (i - k) + (j - k + r)];
					c2 = field[width * (i - k + r) + j];
					c3 = field[width * (i - r) + (j - k)];
					c4 = field[width * i + (j - r)];

					if (c1 == '#' && c2 == '#' && c3 == '#' && c4 == '#')
						count++;
				}
			}
		}
	}

	printf("%u\n", count);

	return 0;
}
