import static java.lang.IO.println;
import static java.lang.IO.readln;

boolean isInvalid(long n) {
    int k = 0;
    long m = n;

    while (m > 0) {
        k++;
        m /= 10;
    }

    for (int p = 1; p <= k; p++) {
        if (k % p != 0)
            continue;

        long q = 1;

        for (int i = 0; i < k; i += p)
            q *= 10;

        long w = q;
        long s = q + 1;

        for (int j = 0; j < p; j++) {
            if (n % s == 0 && n / s < q) return true;
            w *= q;
            s += w;
        }
    }

    return false;
}

void main() {
    String input = readln();

    long total = 0;

    for (String range : input.split(",")) {
        String[] bounds = range.split("-");

        long first = Long.parseLong(bounds[0]);
        long last = Long.parseLong(bounds[1]);

        for (long i = first; i <= last; i++) {
            if (isInvalid(i))
                total += i;
        }
    }

    println(total);
}
