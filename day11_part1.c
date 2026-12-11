#include <stdio.h>
#include <ctype.h>

int main() {
	long long acc = 2026;
	long long val;
	char op;

	long long thresh;
	char cond;

	int parseresult, currchar;

	while (scanf("\nacc = ") != EOF) {
		op = 0;
		cond = 0;
		thresh = 0;

		if (scanf("acc + %lld", &val) == 1) {
			op = '+';
		} else if (scanf("%lld", &val) == 1 && scanf(" - acc") != EOF) {
			op = '-';
		} else {
			printf("ERROR: Wrong syntax\n");
			return 1;
		}

		while (isspace(currchar = getchar()) && currchar != '\n')
			;

		if (currchar == 'i' && getchar() == 'f') {
			parseresult = scanf(" acc %c %lld", &cond, &thresh);

			if (parseresult != EOF && parseresult != 2) {
				printf("ERROR: Wrong guard syntax\n");
				return 1;
			}
		} else if (currchar != '\n') {
			printf("ERROR: Wrong syntax\n");
			return 1;
		}

		switch (cond) {
		case '\0':
			break;
		case '<':
			if (acc >= thresh) continue;
			break;
		case '>':
			if (acc <= thresh) continue;
			break;
		default:
			printf("ERROR: Unknown guard operator\n");
			return 1;
		}

		switch (op) {
		case '+':
			acc += val;
			break;
		case '-':
			acc = val - acc;
			break;
		default:
			printf("ERROR: Unknown operator\n");
			return 1;
		}
	}

	printf("%lld\n", acc);

	return 0;
}
