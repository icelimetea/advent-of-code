#include <stdio.h>

int color_to_pos(int color) {
	switch (color) {
	case 'r': return 0;
	case 'o': return 1;
	case 'y': return 2;
	case 'g': return 3;
	case 'b': return 4;
	case 'v': return 5;
	default: return -1;
	}
}

int main() {
	int color;
	int pos = 0;

	unsigned int dist = 0;

	while ((color = color_to_pos(getchar())) >= 0) {
		if (color <= pos) {
			dist += color - pos + 6;
		} else {
			dist += color - pos;
		}

		pos = color;
	}

	printf("%u\n", dist);

	return 0;
}
