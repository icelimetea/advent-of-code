#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "field.h"

size_t prefixmatch(const char* str, size_t size) {
	size_t pref;
	size_t idx;

	char* mem = malloc(size);

	int mismatch;

	char c;

	for (pref = 1; pref - 1 < size; pref++) {
		mismatch = 0;

		memset(mem, 0, size);

		for (idx = pref; !mismatch && idx < size; idx++) {
			if (str[idx] == '?')
				continue;

			c = str[idx % pref];

			if (c == '?') {
				c = mem[idx % pref];

				if (c == 0) {
					mem[idx % pref] = str[idx];
					continue;
				}
			}

			if (str[idx] != c)
				mismatch = 1;
		}

		if (!mismatch)
			break;
	}

	free(mem);

	return pref;
}

int main() {
	size_t cap = 16;
	size_t len = 0;
	char* line = malloc(cap);

	size_t count = 0;

	while (readline(&line, &cap, &len) >= 0) {
		count += prefixmatch(line, len);
		len = 0;
	}

	printf("%lu\n", count);

	free(line);

	return 0;
}
