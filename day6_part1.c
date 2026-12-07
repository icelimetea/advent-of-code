#include <string.h>
#include <stdlib.h>
#include <stdio.h>

enum {
	MAX_NEIGHBOURS = 4
};

struct grid_node {
	int mark;
	int order;
	unsigned int neighbours[MAX_NEIGHBOURS];
};

int addneighbour(struct grid_node* node, unsigned int neighbour) {
	int idx;

	for (idx = 0; idx < MAX_NEIGHBOURS; idx++) {
		if (node->neighbours[idx] == neighbour)
			return 0;

		if (node->neighbours[idx] == 0) {
			node->neighbours[idx] = neighbour;
			node->order = idx + 1;
			return 0;
		}
	}

	return -1;
}

int addnode(struct grid_node** graph, size_t* capacity, unsigned int node) {
	if (*graph == NULL) {
		*capacity = node + 1;
		*graph = calloc(*capacity, sizeof(struct grid_node));

		return *graph != NULL ? 0 : -1;
	}

	struct grid_node* buf;

	if (node >= *capacity) {
		buf = realloc(*graph, 2 * (*capacity) * sizeof(struct grid_node));

		if (buf == NULL)
			return -1;

		memset(&buf[*capacity], 0, (*capacity) * sizeof(struct grid_node));

		*graph = buf;
		*capacity *= 2;
	}

	return 0;
}

size_t readgraph(struct grid_node** graph) {
	size_t cap;

	unsigned int node, nb;
	unsigned int last = 0;

	int parsed;

	*graph = NULL;

	while (scanf("%d", &parsed) != EOF) {
		if (getchar() != '-')
			goto err;

		if (parsed <= 0)
			goto err;

		node = parsed;

		if (addnode(graph, &cap, node) < 0)
			goto err;

		if (last < node)
			last = node;

		while (scanf("%d", &parsed) != EOF) {
			if (parsed <= 0)
				goto err;

			nb = parsed;

			if (addnode(graph, &cap, nb) < 0)
				goto err;

			if (last < nb)
				last = nb;

			addneighbour(&(*graph)[node], nb);
			addneighbour(&(*graph)[nb], node);

			if (getchar() != ',')
				break;
		}
	}

	if (*graph == NULL)
		goto err;

	if (last == 0)
		goto err;

	return last + 1;
err:
	free(*graph);

	return 0;
}

unsigned int findcorner(struct grid_node* graph, size_t node_count) {
	size_t idx;

	for (idx = 1; idx < node_count; idx++)
		if (graph[idx].order == 2)
			return (unsigned int) idx;

	return 0;
}

unsigned int bfs(struct grid_node* graph, size_t node_count, unsigned int* corner) {
	unsigned int* queue = calloc(node_count, sizeof(unsigned int));
	size_t size = 0;
	size_t idx = 0;

	int* seen = calloc(node_count, sizeof(unsigned int));

	size_t start, end;
	struct grid_node* node;
	unsigned int nb;
	unsigned int center = 0;

	int nb_idx;

	seen[*corner] = 1;

	for (nb_idx = 0; nb_idx < graph[*corner].order; nb_idx++) {
		nb = graph[*corner].neighbours[nb_idx];

		if (!seen[nb]) {
			queue[size++] = nb;
			seen[nb] = 1;
		}
	}

	*corner = 0;

	while (idx < size) {
		for (start = idx, end = size; idx < end; idx++) {
			if (graph[queue[idx]].order == 2) {
				*corner = queue[idx];
				break;
			}
		}

		for (idx = start; idx < end; idx++) {
			node = &graph[queue[idx]];

			if (*corner > 0) {
				if (node->mark) {
					center = queue[idx];
				} else {
					node->mark = 1;
				}

				continue;
			}

			for (nb_idx = 0; nb_idx < node->order; nb_idx++) {
				nb = node->neighbours[nb_idx];

				if (!seen[nb]) {
					queue[size++] = nb;
					seen[nb] = 1;
				}
			}
		}
	}

	free(queue);
	free(seen);

	return center;
}

int main() {
	struct grid_node* graph;
	size_t node_count = readgraph(&graph);

	if (node_count == 0) {
		printf("ERROR: Unable to read graph\n");
		return 1;
	}

	unsigned int corner = findcorner(graph, node_count);

	if (corner == 0) {
		printf("ERROR: Not a grid graph\n");
		return 1;
	}

	bfs(graph, node_count, &corner);

	if (corner == 0) {
		printf("ERROR: Not a grid graph\n");
		return 1;
	}

	unsigned int center = bfs(graph, node_count, &corner);

	if (center == 0 || corner == 0) {
		printf("ERROR: Not a grid graph\n");
		return 1;
	}

	printf("center: %u\n", center);

	free(graph);

	return 0;
}
