#include "field.h"

#include <stdlib.h>
#include <stdio.h>

int readline(char** line, size_t* capacity, size_t* length) {
	size_t cap = *capacity;
	size_t idx = *length;

	char* buf = *line;

	int c;

	while ((c = getchar()) != EOF && c != '\n') {
		if (idx >= cap) {
			*line = realloc(buf, 2 * cap);

			if (*line == NULL)
				return -1;

			buf = *line;
			cap *= 2;

			*capacity = cap;
		}

		buf[idx++] = c;
	}

	if (c == EOF && idx == *length)
		return -1;

	*length = idx;

	return 0;
}

int readfield(char** field, size_t* row_size, size_t* col_size) {
	size_t row_cap = 16;
	size_t col_cap = 1;

	size_t row_idx = 0;
	size_t col_idx = 1;

	char* field_buf = malloc(row_cap);

	int c;

	*row_size = 0;

	if (readline(&field_buf, &row_cap, row_size) < 0)
		goto err;

	*field = field_buf;

	while ((c = getchar()) != EOF) {
		if (c == '\n') {
			if (row_idx == 0)
				break;

			if (row_idx != (*row_size))
				goto err;

			row_idx = 0;
			col_idx++;

			continue;
		}

		if (row_idx >= (*row_size))
			goto err;

		if ((*row_size) * col_idx + row_idx >= (*row_size) * col_cap) {
			*field = realloc(field_buf, 2 * (*row_size) * col_cap);

			if (*field == NULL)
				goto err;

			field_buf = *field;
			col_cap *= 2;
		}

		field_buf[(*row_size) * col_idx + row_idx] = c;

		row_idx++;
	}

	*col_size = col_idx;

	return 0;
err:
	free(field_buf);

	return -1;
}
