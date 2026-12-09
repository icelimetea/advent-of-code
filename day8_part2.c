#include <string.h>
#include <stdio.h>
#include <math.h>

unsigned int parentcell(unsigned long long seed_len, unsigned long long idx) {
	double block = ceil(sqrt(2 * (idx - seed_len) + 0.25) - 0.5);
	unsigned long long off = seed_len + (block + 1) * block / 2 - idx;
	return block + off;
}

int main() {
	char seed[9] = {0};
	unsigned int pwd_start;
	unsigned int pwd_length;

	scanf("\nSeed: %8s", seed);
	scanf("\nPassword start: %u", &pwd_start);
	scanf("\nPassword length: %u", &pwd_length);

	unsigned int seed_len = strlen(seed);
	unsigned int idx;

	unsigned long long cell;

	for (idx = 0; idx < pwd_length; idx++) {
		cell = pwd_start + idx + 100000000000000LLU;

		while (cell > seed_len)
			cell = parentcell(seed_len, cell);

		putchar(seed[cell - 1]);
	}

	putchar('\n');

	return 0;
}
