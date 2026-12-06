#include <stdio.h>
#include <stdlib.h>

enum { MAX_ID = 1000 };

struct id_entry {
	int id;
	unsigned int count;
};

int compare(const void* first, const void* second) {
	struct id_entry* e1 = (struct id_entry*) first;
	struct id_entry* e2 = (struct id_entry*) second;

	return e1->count - e2->count;
}

int main() {
	struct id_entry ids[MAX_ID] = {0};
	int len = 0;
	int curr_id;

	while (scanf("%d", &curr_id) != EOF) {
		if (curr_id < 0 || curr_id >= MAX_ID) {
			fprintf(stderr, "ID is out of range: %d\n", curr_id);
			continue;
		}

		if (ids[curr_id].count == 0)
			len++;

		ids[curr_id].id = curr_id;
		ids[curr_id].count++;
	}

	qsort(ids, MAX_ID, sizeof(struct id_entry), compare);

	if (len >= 3)
		printf("%d\n", ids[MAX_ID - len].id * ids[MAX_ID - len + 1].id * ids[MAX_ID - len + 2].id);

	return 0;
}
