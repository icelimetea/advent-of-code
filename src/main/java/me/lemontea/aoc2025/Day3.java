import static java.lang.IO.println;
import static java.lang.IO.readln;

long maximumVoltage(char[] batteries, int start, int end, int amount, long accumulator) {
    if (amount <= 0)
        return accumulator;

    char digit = batteries[start];
    int idx = start;

    for (int i = start; i < end; i++) {
        if (digit < batteries[i] && end - i >= amount) {
            digit = batteries[i];
            idx = i;
        }

        if (digit == '9')
            break;
    }

    return maximumVoltage(batteries, idx + 1, end, amount - 1, 10 * accumulator + (digit - '0'));
}

void main() {
    String bank;

    long total = 0;

    while (!(bank = readln()).isEmpty()) {
        char[] batteries = bank.toCharArray();
        total += maximumVoltage(batteries, 0, batteries.length, 12, 0);
    }

    println(total);
}