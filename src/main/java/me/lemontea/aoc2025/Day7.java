import static java.lang.IO.println;
import static java.lang.IO.readln;

void main() {
    long[] cells = null;
    String line;

    while (!(line = readln()).isEmpty()) {
        int startPoint = line.indexOf('S');

        if (startPoint != -1) {
            cells = new long[line.length()];
            cells[startPoint] = 1;
            continue;
        }

        if (cells == null) {
            println("Starting line expected!");
            break;
        }

        for (int i = 0; i < line.length(); i++) {
            if (line.charAt(i) == '^') {
                if (i > 0)
                    cells[i - 1] += cells[i];

                if (i + 1 < cells.length)
                    cells[i + 1] += cells[i];

                cells[i] = 0;
            }
        }
    }

    if (cells == null)
        return;

    long total = 0;

    for (long n : cells)
        total += n;

    println(total);
}