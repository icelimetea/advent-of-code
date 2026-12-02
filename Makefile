CFLAGS+=-Wall -Wextra -Werror -ansi

PROGRAMS=day1_part1\
	 day1_part2\
	 day2_part1\
	 day2_part2

day1_part1: day1_part1.c
	${CC} ${CFLAGS} -o day1_part1 day1_part1.c

day1_part2: day1_part2.c
	${CC} ${CFLAGS} -o day1_part2 day1_part2.c

day2_part1: day2_part1.c
	${CC} ${CFLAGS} -o day2_part1 day2_part1.c

day2_part2: day2_part2.c
	${CC} ${CFLAGS} -o day2_part2 day2_part2.c

.PHONY: clean
clean:
	rm -f ${PROGRAMS}
