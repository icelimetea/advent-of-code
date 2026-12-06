#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

const char* BUTTON_OCT = "oct";
const char* BUTTON_BKSP = "bksp";

enum limits {
	MAX_NUMBER = 10000
};

enum button_action {
	APPEND, SUBST, MUL, DIV, OCT, BKSP
};

struct button {
	enum button_action action;
	unsigned int lhs;
	unsigned int rhs;
};

int readbutton(struct button* button) {
	size_t idx;

	int c = getchar();

	button->lhs = 0;
	button->rhs = 0;

	switch (c) {
	case 'o':
		for (idx = 0; BUTTON_OCT[idx] != 0; idx++) {
			if (c != BUTTON_OCT[idx])
				return -1;

			c = getchar();
		}

		if (c != ']')
			return -1;

		button->action = OCT;

		return 0;
	case 'b':
		for (idx = 0; BUTTON_BKSP[idx] != 0; idx++) {
			if (c != BUTTON_BKSP[idx])
				return -1;

			c = getchar();
		}

		if (c != ']')
			return -1;

		button->action = BKSP;

		return 0;
	case '*':
		button->action = MUL;

		break;
	case '/':
		button->action = DIV;

		break;
	default:
		if (!isdigit(c))
			return -1;

		for (; isdigit(c); c = getchar())
			button->lhs = 10 * button->lhs + (c - '0');

		switch (c) {
		case '-':
			if (getchar() != '>')
				return -1;

			button->action = SUBST;

			break;
		case ']':
			button->action = APPEND;

			return 0;
		default:
			return -1;
		}
	}

	c = getchar();

	if (!isdigit(c))
		return -1;

	for (; isdigit(c); c = getchar())
		button->rhs = 10 * button->rhs + (c - '0');

	return c == ']' ? 0 : -1;
}

int readbuttons(struct button** buttons, size_t* length) {
	size_t cap = 16;
	size_t idx = 0;

	struct button* buf = calloc(cap, sizeof(struct button));

	int c;

	*buttons = buf;

	while ((c = getchar()) != EOF) {
		if (isspace(c))
			continue;

		if (c != '[')
			goto err;

		if (idx >= cap) {
			*buttons = realloc(buf, 2 * cap * sizeof(struct button));

			if (*buttons == NULL)
				goto err;

			buf = *buttons;
			cap *= 2;
		}

		if (readbutton(&buf[idx++]) < 0)
			goto err;
	}

	*length = idx;

	return 0;
err:
	free(buf);

	return -1;
}

unsigned int transform(struct button* button, unsigned int value) {
	unsigned int tmp, digit;

	int idx;

	switch (button->action) {
	case APPEND:
		return 10 * value + button->lhs;
	case SUBST:
		idx = 0;

		for (tmp = 0; value > 0; value /= 10) {
			tmp = 10 * tmp + value % 10;
			idx++;
		}

		do {
			digit = tmp % 10;

			if (digit == button->lhs)
				digit = button->rhs;

			value = 10 * value + digit;

			tmp /= 10;
		} while (--idx > 0);

		return value;
	case MUL:
		return value * button->rhs;
	case DIV:
		return value / button->rhs;
	case OCT:
		tmp = 0;

		for (idx = 30; idx >= 0; idx -= 3)
			tmp = 10 * tmp + ((value >> idx) & 0b111);

		return tmp;
	case BKSP:
		return value / 10;
	default:
		return 0; /* Should not happen :P */
	}
}

unsigned int dfs(struct button* buttons, size_t buttons_count, int* seen, size_t max_presses, unsigned int value) {
	unsigned int count = 0;
	unsigned int tmp;

	size_t idx;

	for (idx = 0; idx < buttons_count; idx++) {
		tmp = transform(&buttons[idx], value);

		if (tmp >= MAX_NUMBER)
			continue;

		if (!seen[tmp]) {
			count += tmp;
			seen[tmp] = 1;
		}

		if (max_presses > 1)
			count += dfs(buttons, buttons_count, seen, max_presses - 1, tmp);
	}

	return count;
}

int main() {
	struct button* buttons;
	size_t length;

	int seen[MAX_NUMBER] = {0};

	if (readbuttons(&buttons, &length) < 0) {
		printf("ERROR: Can't read buttons\n");
		return 1;
	}

	printf("%u\n", dfs(buttons, length, seen, 3, 0));

	return 0;
}
