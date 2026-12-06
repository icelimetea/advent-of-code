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
	int prev_color, color;

	unsigned int colors[6] = {0};

	while ((color = color_to_pos(getchar())) >= 0)
		colors[color]++;

	unsigned int dist = 6 * colors[0];

	for (prev_color = 0, color = 5; color > 0; color--) {
		if (colors[color] > 0) {
			dist += 6 * (colors[color] - 1);

			if (color <= prev_color) {
				dist += color - prev_color + 6;
			} else {
				dist += color - prev_color;
			}

			prev_color = color;
		}
	}

	printf("%u\n", dist);

	return 0;
}
