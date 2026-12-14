#include <string.h>
#include <stdlib.h>
#include <stdio.h>

enum { MAX_NAME_LENGTH = 6 };

enum relation_type {
	REL_AT,
	REL_FROM,
	REL_BETWEEN
};

struct relation {
	char point[MAX_NAME_LENGTH + 1];

	enum relation_type type;

	union {
		struct {
			int x;
			int y;
		} at;

		struct {
			char origin[MAX_NAME_LENGTH + 1];

			int dx;
			int dy;
		} from;

		struct {
			char point1[MAX_NAME_LENGTH + 1];
			char point2[MAX_NAME_LENGTH + 1];
		} between;
	};
};

int executeprogram(struct relation* prog, size_t length, char* point_name, int* outx, int* outy) {
	size_t idx;

	for (idx = 0; idx < length; idx++)
		if (strcmp(prog[idx].point, point_name) == 0)
			break;

	if (idx == length)
		return -1;

	struct relation* rel = &prog[idx];

	int px, py;

	switch (rel->type) {
	case REL_AT:
		*outx = rel->at.x;
		*outy = rel->at.y;

		return 0;
	case REL_FROM:
		if (executeprogram(prog, length, rel->from.origin, outx, outy) < 0)
			return -1;

		*outx += rel->from.dx;
		*outy += rel->from.dy;

		return 0;
	case REL_BETWEEN:
		if (executeprogram(prog, length, rel->between.point1, &px, &py) < 0)
			return -1;

		if (executeprogram(prog, length, rel->between.point2, outx, outy) < 0)
			return -1;

		*outx = (*outx + px) / 2;
		*outy = (*outy + py) / 2;

		return 0;
	default:
		return -1;
	}
}

int readrelation(struct relation* rel) {
	memset(rel, 0, sizeof(struct relation));

	if (scanf("\n%6[A-Z]", rel->point) == EOF)
		return -1;

	if (scanf(" is ") == EOF)
		return -1;

	if (scanf("at %d,%d", &rel->at.x, &rel->at.y) == 2) {
		rel->type = REL_AT;
		return 0;
	}

	if (scanf("between %6[A-Z] and %6[A-Z]", rel->between.point1, rel->between.point2) == 2) {
		rel->type = REL_BETWEEN;
		return 0;
	}

	if (scanf("%d,%d from %6[A-Z]", &rel->from.dx, &rel->from.dy, rel->from.origin) == 3) {
		rel->type = REL_FROM;
		return 0;
	}

	return -1;
}

int main() {
	size_t cap = 16;
	size_t len = 0;
	struct relation* prog = calloc(cap, sizeof(struct relation));
	struct relation* buf;

	struct relation rel;

	while (readrelation(&rel) >= 0) {
		if (len >= cap) {
			buf = realloc(prog, 2 * cap * sizeof(struct relation));

			if (buf == NULL)
				goto fail;

			prog = buf;
			cap *= 2;
		}

		prog[len++] = rel;
	}

	int sx, sy;

	if (executeprogram(prog, len, "SHOVEL", &sx, &sy) < 0)
		goto fail;

	printf("(%d, %d)\n", sx, sy);

	free(prog);

	return 0;
fail:
	free(prog);

	return 1;
}
