#include <string.h>
#include <stdlib.h>
#include <stdio.h>

enum {
	MAX_NEIGHBOURS = 4
};

enum {
	OCCUPIED_BIT	= 0b001,
	CORNER_BIT	= 0b010,
	DIAGONAL_BIT	= 0b100
};

struct grid_node {
	int mark;
	int order;
	unsigned int neighbours[MAX_NEIGHBOURS];
};

struct grid_node* getnode(struct grid_node* graph, unsigned int node) {
	if ((graph[node].mark & OCCUPIED_BIT) == 0)
		return NULL;

	return &graph[node];
}

int addnode(struct grid_node** graph, size_t* capacity, unsigned int node) {
	if (node == 0)
		return -1;

	if (*graph == NULL) {
		*capacity = node + 1;
		*graph = calloc(*capacity, sizeof(struct grid_node));

		if (*graph == NULL)
			return -1;

		(*graph)[node].mark |= OCCUPIED_BIT;

		return 0;
	}

	struct grid_node* buf = *graph;
	size_t old_capacity;

	if (node >= *capacity) {
		for (old_capacity = *capacity; node >= *capacity; *capacity *= 2)
			;

		buf = realloc(*graph, (*capacity) * sizeof(struct grid_node));

		if (buf == NULL)
			return -1;

		memset(&buf[old_capacity], 0, (*capacity - old_capacity) * sizeof(struct grid_node));

		*graph = buf;
	}

	buf[node].mark |= OCCUPIED_BIT;

	return 0;
}

int addneighbour(struct grid_node* graph, unsigned int node, unsigned int neighbour) {
	struct grid_node* ptr = getnode(graph, node);

	if (ptr == NULL)
		return -1;

	int idx;

	for (idx = 0; idx < MAX_NEIGHBOURS; idx++) {
		if (ptr->neighbours[idx] == neighbour)
			return 0;

		if (ptr->neighbours[idx] == 0) {
			ptr->neighbours[idx] = neighbour;
			ptr->order = idx + 1;
			return 0;
		}
	}

	return -1;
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

			addneighbour(*graph, node, nb);
			addneighbour(*graph, nb, node);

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
	struct grid_node* node;

	size_t idx;

	for (idx = 1; idx < node_count; idx++) {
		node = getnode(graph, idx);

		if (node == NULL)
			continue;

		if (node->order == 2)
			return (unsigned int) idx;
	}

	return 0;
}

unsigned int bfs(struct grid_node* graph, size_t node_count, unsigned int* corner) {
	struct grid_node* corner_node = getnode(graph, *corner);

	if (corner_node == NULL)
		return 0;

	unsigned int* queue = calloc(node_count, sizeof(unsigned int));
	size_t size = 0;
	size_t idx = 0;

	int* seen = calloc(node_count, sizeof(unsigned int));

	size_t start, end;
	struct grid_node* node;
	unsigned int nb;
	unsigned int center = 0;

	int nb_idx;

	corner_node->mark |= CORNER_BIT;

	queue[size++] = *corner;
	seen[*corner] = 1;

	*corner = 0;

	while (idx < size) {
		start = idx, end = size;

		if (*corner == 0) {
			for (; idx < end; idx++) {
				node = getnode(graph, queue[idx]);

				if (node == NULL)
					continue;

				if ((node->mark & CORNER_BIT) != 0)
					continue;

				if (node->order == 2) {
					*corner = queue[idx];
					break;
				}
			}
		}

		for (idx = start; idx < end; idx++) {
			node = getnode(graph, queue[idx]);

			if (node == NULL)
				continue;

			if (*corner > 0) {
				if ((node->mark & CORNER_BIT) != 0)
					continue;

				if ((node->mark & DIAGONAL_BIT) != 0)
					center = queue[idx];

				node->mark |= DIAGONAL_BIT;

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
		printf("ERROR: Not a grid\n");
		return 1;
	}

	bfs(graph, node_count, &corner);

	if (corner == 0) {
		printf("ERROR: Not a grid\n");
		return 1;
	}

	unsigned int center = bfs(graph, node_count, &corner);

	if (center == 0 || corner == 0) {
		printf("ERROR: Not a grid\n");
		return 1;
	}

	printf("Center: %u\n", center);

	free(graph);

	return 0;
}
