#include <string.h>
#include <stdio.h>
#include <math.h>

unsigned int parentcell(unsigned int seed_len, unsigned int idx) {
	double block = ceil(sqrt(2 * (idx - seed_len) + 2.25) - 0.5);
	unsigned int off = seed_len + (block + 1) * block / 2 - idx - 1;
	return block + off - 1;
}

int main() {
	char seed[9] = {0};
	unsigned int pwd_start;
	unsigned int pwd_length;

	scanf("\nSeed: %8s", seed);
	scanf("\nPassword start: %u", &pwd_start);
	scanf("\nPassword length: %u", &pwd_length);

	unsigned int seed_len = strlen(seed);
	unsigned int idx, cell;

	for (idx = 0; idx < pwd_length; idx++) {
		cell = pwd_start + idx - 1;

		while (cell >= seed_len)
			cell = parentcell(seed_len, cell);

		putchar(seed[cell]);
	}

	putchar('\n');

	return 0;
}
