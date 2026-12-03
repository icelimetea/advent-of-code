#include "field.h"

#include <stdlib.h>
#include <stdio.h>

int readline(char** line, size_t* length) {
	size_t cap = 16;
	size_t idx = 0;

	char* buf = malloc(cap);

	int c;

	*line = buf;

	while ((c = getchar()) != EOF && c != '\n') {
		if (idx >= cap) {
			*line = realloc(buf, 2 * cap);

			if (*line == NULL) {
				free(buf);
				return -1;
			}

			buf = *line;
			cap *= 2;
		}

		buf[idx++] = c;
	}

	*length = idx;

	return 0;
}

int readfield(char** field, size_t* row_size, size_t* col_size) {
	size_t row_idx, col_idx;
	size_t col_cap;

	char* field_buf;

	int c;

	if (readline(&field_buf, row_size) < 0)
		return -1;

	col_cap = 1;

	row_idx = 0;
	col_idx = 1;

	*field = field_buf;

	while ((c = getchar()) != EOF) {
		if (c == '\n') {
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
