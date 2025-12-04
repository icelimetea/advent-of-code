import me.lemontea.aoc2025.Field;
import me.lemontea.aoc2025.Pair;

import static java.lang.IO.println;
import static java.lang.IO.readln;

Field readField() {
    List<String> lines = new ArrayList<>();

    String line;

    while ((line = readln()) != null) {
        lines.add(line);
    }

    return new Field(lines);
}

int countNeighbours(Field field, int i, int j, char cellType) {
    int count = 0;

    for (int y = Math.max(0, i - 1); y < Math.min(field.getHeight(), i + 2); y++) {
        for (int x = Math.max(0, j - 1); x < Math.min(field.getWidth(), j + 2); x++) {
            if ((y != i || x != j) && field.get(y, x) == cellType)
                count++;
        }
    }

    return count;
}

void main() {
    Field field = readField();
    List<Pair<Integer>> removalList = new ArrayList<>();

    int total = 0;

    do {
        removalList.clear();

        for (int i = 0; i < field.getHeight(); i++) {
            for (int j = 0; j < field.getWidth(); j++) {
                if (field.get(i, j) != '@')
                    continue;

                if (countNeighbours(field, i, j, '@') < 4)
                    removalList.add(new Pair<>(i, j));
            }
        }

        for (Pair<Integer> point : removalList)
            field.set(point.first(), point.second(), '.');

        total += removalList.size();
    } while (!removalList.isEmpty());

    println(total);
}