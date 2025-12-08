import me.lemontea.aoc2025.Triple;
import me.lemontea.aoc2025.UnionFind;
import me.lemontea.aoc2025.WeightedPair;

import static java.lang.IO.println;
import static java.lang.IO.readln;

void main() {
    List<Triple> junctions = new ArrayList<>();

    String line;

    while (!(line = readln()).isEmpty()) {
        String[] parts = line.split(",");
        junctions.add(new Triple(
                Integer.parseInt(parts[0]),
                Integer.parseInt(parts[1]),
                Integer.parseInt(parts[2])
        ));
    }

    Queue<WeightedPair> edges = new PriorityQueue<>();

    for (int i = 0; i < junctions.size(); i++) {
        for (int j = i + 1; j < junctions.size(); j++) {
            Triple point1 = junctions.get(i);
            Triple point2 = junctions.get(j);

            long dX = point1.x() - point2.x();
            long dY = point1.y() - point2.y();
            long dZ = point1.z() - point2.z();

            edges.add(new WeightedPair(i, j, Math.sqrt(dX * dX + dY * dY + dZ * dZ)));
        }
    }

    UnionFind unionFind = new UnionFind(junctions.size());

    long result = -1;

    while (!edges.isEmpty()) {
        WeightedPair edge = edges.remove();

        if (unionFind.union(edge.first(), edge.second())) {
            long x1 = junctions.get(edge.first()).x();
            long x2 = junctions.get(edge.second()).x();
            result = x1 * x2;
        }
    }

    println(result);
}