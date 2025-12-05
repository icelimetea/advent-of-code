import static java.lang.IO.println;
import static java.lang.IO.readln;

void main() {
    NavigableMap<Long, PointType> indexes = new TreeMap<>();

    String line;

    while (!(line = readln()).isEmpty()) {
        String[] range = line.split("-");

        long start = Long.parseLong(range[0]);
        long stop = Long.parseLong(range[1]);

        NavigableMap<Long, PointType> submap = indexes.subMap(start, true, stop, true);

        if (submap.isEmpty()) {
            Map.Entry<Long, PointType> before = indexes.lowerEntry(start);
            Map.Entry<Long, PointType> after = indexes.higherEntry(stop);

            if (before != null && after != null && before.getValue().canMakeSegmentWith(after.getValue()))
                continue;

            putSegment(indexes, start, stop);
            continue;
        }

        PointType firstPoint = submap.firstEntry().getValue();
        PointType lastPoint = submap.lastEntry().getValue();

        submap.clear();

        if (firstPoint.isStart() && lastPoint.isEnd()) {
            putSegment(indexes, start, stop);
        } else if (firstPoint.isStart()) {
            indexes.put(start, PointType.START);
        } else if (lastPoint.isEnd()) {
            indexes.put(stop, PointType.END);
        }
    }

    println(countTotal(indexes.entrySet()));
}

long countTotal(Iterable<Map.Entry<Long, PointType>> points) {
    long total = 0;
    long prev = 0;

    for (Map.Entry<Long, PointType> entry : points) {
        switch (entry.getValue()) {
            case START -> prev = entry.getKey();
            case JOINT -> total++;
            case END -> total += entry.getKey() - prev + 1;
        }
    }

    return total;
}

void putSegment(Map<Long, PointType> segments, long start, long stop) {
    if (start == stop) {
        segments.put(start, PointType.JOINT);
    } else {
        segments.put(start, PointType.START);
        segments.put(stop, PointType.END);
    }
}

enum PointType {
    START,
    END,
    JOINT;

    public boolean canMakeSegmentWith(PointType other) {
        return this == START && other == END;
    }

    public boolean isStart() {
        return this == START || this == JOINT;
    }

    public boolean isEnd() {
        return this == END || this == JOINT;
    }
}