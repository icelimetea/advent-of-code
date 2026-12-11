CFLAGS+=-Wall -Wextra -Werror -ansi

PROGRAMS=day1_part1\
	 day1_part2\
	 day2_part1\
	 day2_part2\
	 day3_part1\
	 day3_part2\
	 day4_part1\
	 day4_part2\
	 day5_part1\
	 day5_part2\
	 day6_part1\
	 day6_part2\
	 day7_part1\
	 day7_part2\
	 day8_part1\
	 day8_part2\
	 day9_part1\
	 day9_part2\
	 day10_part1\
	 day10_part2\
	 day11_part1\
	 day11_part2

day1_part1: day1_part1.c
	${CC} ${CFLAGS} -o day1_part1 day1_part1.c

day1_part2: day1_part2.c
	${CC} ${CFLAGS} -o day1_part2 day1_part2.c

day2_part1: day2_part1.c
	${CC} ${CFLAGS} -o day2_part1 day2_part1.c

day2_part2: day2_part2.c
	${CC} ${CFLAGS} -o day2_part2 day2_part2.c

day3_part1: day3_part1.c field.h field.c
	${CC} ${CFLAGS} -o day3_part1 field.c day3_part1.c

day3_part2: day3_part2.c field.h field.c
	${CC} ${CFLAGS} -o day3_part2 field.c day3_part2.c

day4_part1: day4_part1.c field.h field.c
	${CC} ${CFLAGS} -o day4_part1 field.c day4_part1.c

day4_part2: day4_part2.c field.h field.c
	${CC} ${CFLAGS} -o day4_part2 field.c day4_part2.c

day5_part1: day5_part1.c
	${CC} ${CFLAGS} -o day5_part1 day5_part1.c

day5_part2: day5_part2.c
	${CC} ${CFLAGS} -o day5_part2 day5_part2.c

day6_part1: day6_part1.c
	${CC} ${CFLAGS} -o day6_part1 day6_part1.c

day6_part2: day6_part2.c
	${CC} ${CFLAGS} -o day6_part2 day6_part2.c

day7_part1: day7_part1.c
	${CC} ${CFLAGS} -o day7_part1 day7_part1.c

day7_part2: day7_part2.c
	${CC} ${CFLAGS} -o day7_part2 day7_part2.c

day8_part1: day8_part1.c
	${CC} ${CFLAGS} -lm -o day8_part1 day8_part1.c

day8_part2: day8_part2.c
	${CC} ${CFLAGS} -lm -o day8_part2 day8_part2.c

day9_part1: day9_part1.c field.h field.c
	${CC} ${CFLAGS} -o day9_part1 field.c day9_part1.c

day9_part2: day9_part2.c field.h field.c
	${CC} ${CFLAGS} -o day9_part2 field.c day9_part2.c

day10_part1: day10_part1.c field.h field.c
	${CC} ${CFLAGS} -o day10_part1 field.c day10_part1.c

day10_part2: day10_part2.c field.h field.c
	${CC} ${CFLAGS} -o day10_part2 field.c day10_part2.c

day11_part1: day11_part1.c field.h field.c
	${CC} ${CFLAGS} -o day11_part1 field.c day11_part1.c

day11_part2: day11_part2.c field.h field.c
	${CC} ${CFLAGS} -o day11_part2 field.c day11_part2.c

.PHONY: clean
clean:
	rm -f ${PROGRAMS}
