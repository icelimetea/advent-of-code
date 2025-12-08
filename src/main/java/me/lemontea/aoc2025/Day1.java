import static java.lang.IO.println;
import static java.lang.IO.readln;

void main() {
    String line;

    int total = 50;
    int answer = 0;

    while (!(line = readln()).isEmpty()) {
        int delta = line.charAt(0) == 'L' ? -1 : 1;
        int num = Integer.parseUnsignedInt(line.substring(1));
        for (int i = 0; i < num; i++) {
            total = (100 + (total + delta) % 100) % 100;
            if (total == 0) answer++;
        }
    }

    println(answer);
}
