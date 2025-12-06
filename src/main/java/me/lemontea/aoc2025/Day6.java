import me.lemontea.aoc2025.Field;

import static java.lang.IO.println;
import static java.lang.IO.readln;

void main() {
    List<String> lines = new ArrayList<>();

    String line;

    while (!(line = readln()).isEmpty())
        lines.add(line);

    println(solve(new Field(lines)));
}

long solve(Field problem) {
    long total = 0;

    char operator = '\0';
    List<Long> operands = new ArrayList<>();

    for (int i = 0; i < problem.getWidth(); i++) {
        char op = problem.get(problem.getHeight() - 1, i);

        if (op != ' ') {
            if (operator != '\0') {
                total += compute(operator, operands);
                operands.clear();
            }

            operator = op;
        }

        long num = 0;

        for (int j = 0; j < problem.getHeight() - 1; j++) {
            char digit = problem.get(j, i);

            if (digit != ' ') {
                num *= 10;
                num += digit - '0';
            }
        }

        if (num > 0)
            operands.add(num);
    }

    if (operator != '\0') {
        total += compute(operator, operands);
        operands.clear();
    }

    return total;
}

long compute(char operator, List<Long> operands) {
    long result;

    switch (operator) {
        case '+' -> {
            result = 0;
            for (long value : operands) result += value;
        }
        case '*' -> {
            result = 1;
            for (long value : operands) result *= value;
        }
        default -> throw new IllegalArgumentException("Unknown operator");
    }

    return result;
}