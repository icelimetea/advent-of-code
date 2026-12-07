#include <string.h>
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
	struct relation rel;

	printf("Minimize xSHOVEL\nSubject To\n");

	while (readrelation(&rel) >= 0) {
		switch (rel.type) {
		case REL_AT:
			printf("\tx%s = %d\n", rel.point, rel.at.x);
			printf("\ty%s = %d\n", rel.point, rel.at.y);
			break;
		case REL_FROM:
			printf("\tx%s - x%s = %d\n", rel.point, rel.from.origin, rel.from.dx);
			printf("\ty%s - y%s = %d\n", rel.point, rel.from.origin, rel.from.dy);
			break;
		case REL_BETWEEN:
			printf("\tx%s - 0.5 x%s - 0.5 x%s = 0\n", rel.point, rel.between.point1, rel.between.point2);
			printf("\ty%s - 0.5 y%s - 0.5 y%s = 0\n", rel.point, rel.between.point1, rel.between.point2);
			break;
		}
	}

	printf("End\n");

	return 0;
}
