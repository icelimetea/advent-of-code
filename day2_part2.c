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
	int prev_color, color;

	unsigned int colors[6] = {0};

	while ((c = getchar()) != EOF && (color = color_to_pos(c)) >= 0)
		colors[color]++;

	unsigned int dist = 6 * colors[0];

	for (prev_color = 0, color = 5; color > 0; color--) {
		if (colors[color] > 0) {
			dist += 6 * (colors[color] - 1);
			dist += color - prev_color;

			if (color <= prev_color)
				dist += 6;

			prev_color = color;
		}
	}

	printf("%u\n", dist);

	return 0;
}
