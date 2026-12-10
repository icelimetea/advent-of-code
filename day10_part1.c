#include <stdlib.h>
#include <stdio.h>
#include "field.h"

struct bfs_node {
	size_t i;
	size_t j;
};

unsigned int bfs(char* field, size_t width, size_t height, size_t i, size_t j) {
	struct bfs_node* queue = calloc(width * height, sizeof(struct bfs_node));
	size_t idx = 0;
	size_t size = 1;

	int* seen = calloc(width * height, sizeof(int));

	size_t end;
	unsigned int row;

	struct bfs_node* node;

	queue[0].i = i;
	queue[0].j = j;
	seen[width * i + j] = 1;

	for (row = 0; idx < size; row++) {
		for (end = size; idx < end; idx++) {
			node = &queue[idx];

			if (field[width * node->i + node->j] == '#')
				continue;

			if (field[width * node->i + node->j] == 'S')
				goto succ;

			if (node->i > 0 && !seen[width * (node->i - 1) + node->j]) {
				queue[size].i = node->i - 1;
				queue[size].j = node->j;
				seen[width * queue[size].i + queue[size].j] = 1;
				size++;
			}

			if (node->j > 0 && !seen[width * node->i + (node->j - 1)]) {
				queue[size].i = node->i;
				queue[size].j = node->j - 1;
				seen[width * queue[size].i + queue[size].j] = 1;
				size++;
			}

			if (node->i + 1 < height && !seen[width * (node->i + 1) + node->j]) {
				queue[size].i = node->i + 1;
				queue[size].j = node->j;
				seen[width * queue[size].i + queue[size].j] = 1;
				size++;
			}

			if (node->j + 1 < width  && !seen[width * node->i + (node->j + 1)]) {
				queue[size].i = node->i;
				queue[size].j = node->j + 1;
				seen[width * queue[size].i + queue[size].j] = 1;
				size++;
			}
		}
	}

	free(queue);
	free(seen);

	return 0;
succ:
	free(queue);
	free(seen);

	return row;
}

int main() {
	char* field;
	size_t width, height;

	size_t i, j;

	unsigned int dist;
	unsigned long long total;
	unsigned long long prod = 1;

	while (readfield(&field, &width, &height) >= 0) {
		total = 0;

		for (i = 0; i < height; i++) {
			for (j = 0; j < width; j++) {
				if (field[width * i + j] != '@')
					continue;

				dist = bfs(field, width, height, i, j);

				if (dist == 0) {
					printf("WARN: Can't find path to a shelter\n");
					continue;
				}

				total += dist;
			}
		}

		prod *= total;

		free(field);
	}

	printf("%llu\n", prod);

	return 0;
}
