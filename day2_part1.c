#include <stdio.h>

int color_to_pos(char color) {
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
	int c;
	int color;
	int diff;

	int pos = 0;
	int dist = 0;

	while ((c = getchar()) != EOF && (color = color_to_pos(c)) >= 0) {
		diff = color - pos;

		if (diff <= 0)
			diff += 6;

		dist += diff;
		pos = color;
	}

	printf("%d\n", dist);

	return 0;
}
