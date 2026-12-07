#include <string.h>
#include <stdlib.h>
#include <stdio.h>

enum {
	MAX_NEIGHBOURS = 4
};

enum {
	OCCUPIED_BIT	= 0b01,
	CORNER_BIT	= 0b10
};

struct grid_node {
	int mark;
	int order;
	unsigned int neighbours[MAX_NEIGHBOURS];
	unsigned int coords[2];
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

void bfs(struct grid_node* graph, size_t node_count, int coord, unsigned int* corner) {
	struct grid_node* corner_node = getnode(graph, *corner);

	if (corner_node == NULL)
		return;

	unsigned int* queue = calloc(node_count, sizeof(unsigned int));
	size_t size = 0;
	size_t idx = 0;

	int* seen = calloc(node_count, sizeof(unsigned int));

	size_t start, end;
	struct grid_node* node;
	unsigned int nb;
	unsigned int row;

	int nb_idx;

	corner_node->mark |= CORNER_BIT;

	queue[size++] = *corner;
	seen[*corner] = 1;

	*corner = 0;

	for (row = 0; idx < size; row++) {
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

			node->coords[coord] = row;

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
}

int computegrid(struct grid_node* graph, size_t node_count, unsigned int* side) {
	unsigned int corner = findcorner(graph, node_count);

	if (corner == 0)
		return -1;

	struct grid_node* corner_node = getnode(graph, corner);

	bfs(graph, node_count, 0, &corner);

	if (corner == 0)
		return -1;

	bfs(graph, node_count, 1, &corner);

	if (corner == 0)
		return -1;

	*side = corner_node->coords[0] + corner_node->coords[1];

	struct grid_node* node;
	size_t idx;

	for (idx = 1; idx < node_count; idx++) {
		node = getnode(graph, idx);

		if (node == NULL)
			continue;

		node->coords[1] += node->coords[0] - *side;
		node->coords[1] /= 2;

		node->coords[0] -= node->coords[1];
	}

	return 0;
}

void rotateclockwise(unsigned int* x, unsigned int* y, size_t length, unsigned int side) {
	unsigned int tmp;

	size_t idx;

	for (idx = 0; idx < length; idx++) {
		tmp = x[idx];
		x[idx] = y[idx];
		y[idx] = side - tmp;
	}
}

void flippoints(unsigned int* vec, size_t length, unsigned int side) {
	size_t idx;

	for (idx = 0; idx < length; idx++)
		vec[idx] = side - vec[idx];
}

int trysolve(unsigned int* x, unsigned int* y, size_t coords) {
	if (coords < 3)
		return 1;

	int xfixed[3] = { 47, 29, 56 };
	int yfixed[3] = { 30, 59, 35 };

	size_t coord;

	int dx, dy;

	for (coord = 1; coord < 3; coord++) {
		dx = ((int) x[coord]) - ((int) x[coord - 1]);
		dy = ((int) y[coord]) - ((int) y[coord - 1]);

		if (dx != xfixed[coord] - xfixed[coord - 1])
			return 0;

		if (dy != yfixed[coord] - yfixed[coord - 1])
			return 0;
	}

	dx = xfixed[0] - x[0];
	dy = yfixed[0] - y[0];

	for (coord = 0; coord < coords; coord++) {
		x[coord] += dx;
		y[coord] += dy;
	}

	return 1;
}

int checkrotations(struct grid_node* graph, size_t node_count, unsigned int side) {
	if (node_count <= 2026)
		return -1;

	unsigned int x[4];
	unsigned int y[4];

	struct grid_node* node;
	unsigned int point;

	for (point = 1; point <= 3; point++) {
		node = getnode(graph, point);

		if (node == NULL)
			return -1;

		x[point - 1] = node->coords[0];
		y[point - 1] = node->coords[1];
	}

	node = getnode(graph, 2026);

	if (node == NULL)
		return -1;

	x[3] = node->coords[0];
	y[3] = node->coords[1];

	int rot, flip;

	for (rot = 0; rot < 4; rot++) {
		for (flip = 0; flip < 2; flip++) {
			if (trysolve(x, y, 4)) {
				printf("Possible solution: %u %u\n", x[3], y[3]);
				return 1;
			}

			flippoints(x, 4, side);
		}

		for (flip = 0; flip < 2; flip++) {
			if (trysolve(x, y, 4)) {
				printf("Possible solution: %u %u\n", x[3], y[3]);
				return 1;
			}

			flippoints(y, 4, side);
		}

		rotateclockwise(x, y, 4, side);
	}

	return 0;
}

int main() {
	struct grid_node* graph;
	size_t node_count = readgraph(&graph);

	if (node_count == 0) {
		printf("ERROR: Unable to read graph\n");
		return 1;
	}

	unsigned int side;

	if (computegrid(graph, node_count, &side) < 0) {
		printf("ERROR: Unable to reconstruct the grid\n");
		return 1;
	}

	int status = checkrotations(graph, node_count, side);

	if (status < 0) {
		printf("ERROR: Invalid graph\n");
		return 1;
	}

	if (status == 0) {
		printf("ERROR: Solution not found\n");
		return 1;
	}

	free(graph);

	return 0;
}
