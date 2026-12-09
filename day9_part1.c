#include <stdlib.h>
#include <stdio.h>
#include "field.h"

enum {
	OBSTRUCTION_TILE	= '#',
	DAMAGED_TILE		= '.',
	VERTICAL_TILE		= '|',
	HORIZONTAL_TILE		= '-',
	BELOW_TO_RIGHT_TILE	= 'F',
	BELOW_TO_LEFT_TILE	= '7',
	ABOVE_TO_RIGHT_TILE	= 'L',
	ABOVE_TO_LEFT_TILE	= 'J'
};

const int CONNECTABLE[4][3] = {
	{ VERTICAL_TILE, BELOW_TO_RIGHT_TILE, BELOW_TO_LEFT_TILE },
	{ HORIZONTAL_TILE, ABOVE_TO_LEFT_TILE, BELOW_TO_LEFT_TILE },
	{ VERTICAL_TILE, ABOVE_TO_RIGHT_TILE, ABOVE_TO_LEFT_TILE },
	{ HORIZONTAL_TILE, ABOVE_TO_RIGHT_TILE, BELOW_TO_RIGHT_TILE },
};

const int CORNERS[4] = {
	ABOVE_TO_RIGHT_TILE,
	BELOW_TO_RIGHT_TILE,
	BELOW_TO_LEFT_TILE,
	ABOVE_TO_LEFT_TILE
};

int matchconnectable(char hood[4]) {
	int side, idx;

	int conn1[4] = {0};
	int conn2[4] = {0};

	for (side = 0; side < 4; side++) {
		if (hood[side] == DAMAGED_TILE) {
			conn2[side] = 1;
			continue;
		}

		for (idx = 0; idx < 3; idx++) {
			if (hood[side] == CONNECTABLE[side][idx]) {
				conn1[side] = 1;
				conn2[side] = 1;
				break;
			}
		}
	}

	for (idx = 0; idx < 4; idx++) {
		if (conn1[idx] && conn1[(idx + 1) % 4])
			return CORNERS[idx];

		if (conn2[idx] && conn2[(idx + 1) % 4] && !conn2[(idx + 2) % 4] && !conn2[(idx + 3) % 4])
			return CORNERS[idx];
	}

	if ((conn1[0] && conn1[2]) || (conn2[0] && conn2[2] && !conn2[1] && !conn2[3]))
		return VERTICAL_TILE;

	if ((conn1[1] && conn1[3]) || (conn2[1] && conn2[3] && !conn2[0] && !conn2[2]))
		return HORIZONTAL_TILE;

	return 0;
}

unsigned int basefactor(char tile) {
	switch (tile) {
	case VERTICAL_TILE:		return 2;
	case HORIZONTAL_TILE:		return 3;
	case BELOW_TO_RIGHT_TILE:	return 5;
	case BELOW_TO_LEFT_TILE:	return 7;
	case ABOVE_TO_RIGHT_TILE:	return 11;
	case ABOVE_TO_LEFT_TILE:	return 13;
	default:			return 0;
	}
}

int main() {
	char* field;
	size_t width, height;

	if (readfield(&field, &width, &height) < 0) {
		printf("ERROR: Can't read field\n");
		return 1;
	}

	size_t i, j;
	int comp;
	int changed;

	char hood[4];

	do {
		changed = 0;

		for (i = 0; i < height; i++) {
			for (j = 0; j < width; j++) {
				if (field[width * i + j] != '.')
					continue;

				hood[0] = i > 0 ? field[width * (i - 1) + j] : '#';
				hood[1] = j + 1 < width ? field[width * i + (j + 1)] : '#';
				hood[2] = i + 1 < height ? field[width * (i + 1) + j] : '#';
				hood[3] = j > 0 ? field[width * i + (j - 1)] : '#';

				comp = matchconnectable(hood);

				if (comp == 0)
					continue;

				field[width * i + j] = comp;
				changed = 1;
			}
		}
	} while (changed);

	unsigned long long cost = 0;

	for (i = 0; i < height; i++) {
		fwrite(&field[width * i], 1, width, stdout);
		putchar('\n');
	}

	for (i = 0; i < height; i++)
		for (j = 0; j < width; j++)
			cost += (i + 1000 * j + 1) * basefactor(field[width * i + j]);

	printf("%llu\n", cost);

	free(field);

	return 0;
}
