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

	int conn[4] = {0};
	int obst[4] = {0};

	for (side = 0; side < 4; side++) {
		for (idx = 0; idx < 3; idx++) {
			if (hood[side] == CONNECTABLE[side][idx]) {
				conn[side] = 1;
				break;
			}
		}
	}

	for (side = 0; side < 4; side++)
		obst[side] = !conn[side] && hood[side] != DAMAGED_TILE;

	for (idx = 0; idx < 4; idx++) {
		if (conn[idx] && conn[(idx + 1) % 4])
			return CORNERS[idx];

		if (obst[idx] || obst[(idx + 1) % 4])
			continue;

		if (obst[(idx + 2) % 4] && obst[(idx + 3) % 4])
			return CORNERS[idx];
	}

	if ((conn[0] && conn[2]) || (!obst[0] && !obst[2] && obst[1] && obst[3]))
		return VERTICAL_TILE;

	if ((conn[1] && conn[3]) || (!obst[1] && !obst[3] && obst[0] && obst[2]))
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

	for (i = 0; i < height; i++)
		for (j = 0; j < width; j++)
			cost += (i + 1000 * j + 1) * basefactor(field[width * i + j]);

	printf("%llu\n", cost);

	free(field);

	return 0;
}
