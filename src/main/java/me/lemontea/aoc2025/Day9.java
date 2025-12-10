import me.lemontea.aoc2025.LoopIntersector;
import me.lemontea.aoc2025.Pair;

import static java.lang.IO.println;
import static java.lang.IO.readln;

void main(String[] args) {
    List<Pair> points = new ArrayList<>();
    String line;

    while (!(line = readln()).isEmpty()) {
        String[] parts = line.split(",");
        points.add(new Pair(Integer.parseInt(parts[0]), Integer.parseInt(parts[1])));
    }

    LoopIntersector intersector = new LoopIntersector(points);

    long area = 0;

    for (int i = 0; i < points.size(); i++) {
        for (int j = i + 1; j < points.size(); j++) {
            Pair point1 = points.get(i);
            Pair point2 = points.get(j);
            Pair ephemeral1 = new Pair(point1.first(), point2.second());
            Pair ephemeral2 = new Pair(point2.first(), point1.second());

            if (!intersector.isReachable(point1, ephemeral1))
                continue;

            if (!intersector.isReachable(point1, ephemeral2))
                continue;

            if (!intersector.isReachable(point2, ephemeral1))
                continue;

            if (!intersector.isReachable(point2, ephemeral2))
                continue;

            long dX = Math.abs(point1.first() - point2.first()) + 1;
            long dY = Math.abs(point1.second() - point2.second()) + 1;

            area = Math.max(area, dX * dY);
        }
    }

    println(area);
}
