package me.lemontea.aoc2025;

import java.util.*;

public final class LoopIntersector {
    private final NavigableMap<Integer, NavigableMap<Integer, Segment>> verticalSegments = new TreeMap<>();
    private final NavigableMap<Integer, NavigableMap<Integer, Segment>> horizontalSegments = new TreeMap<>();

    public LoopIntersector(List<Pair> loopPoints) {
        for (int i = 1; i <= loopPoints.size(); i++) {
            Pair prev = loopPoints.get(i - 1);
            Pair curr = loopPoints.get(i % loopPoints.size());

            Direction direction = Direction.getDirection(prev, curr);

            if (direction == Direction.LEFT || direction == Direction.RIGHT) {
                horizontalSegments
                        .computeIfAbsent(curr.second(), _ -> new TreeMap<>())
                        .put(prev.first(), new Segment(prev, curr));
            } else {
                verticalSegments
                        .computeIfAbsent(curr.first(), _ -> new TreeMap<>())
                        .put(prev.second(), new Segment(prev, curr));
            }
        }
    }

    public boolean isReachable(Pair a, Pair b) {
        Direction direction = Direction.getDirection(a, b);

        NavigableMap<Integer, NavigableMap<Integer, Segment>> overlappersMap;
        NavigableMap<Integer, NavigableMap<Integer, Segment>> perpendicularsMap;
        int segmentStart;
        int segmentEnd;
        int segmentLevel;

        if (direction == Direction.RIGHT || direction == Direction.LEFT) {
            overlappersMap = horizontalSegments;
            perpendicularsMap = verticalSegments;
            segmentStart = a.first();
            segmentEnd = b.first();
            segmentLevel = a.second();
        } else {
            overlappersMap = verticalSegments;
            perpendicularsMap = horizontalSegments;
            segmentStart = a.second();
            segmentEnd = b.second();
            segmentLevel = a.first();
        }

        Iterator<Segment> overlappers;

        if (segmentStart <= segmentEnd) {
            overlappers =
                    overlappersMap
                            .get(segmentLevel)
                            .values()
                            .iterator();
            perpendicularsMap = perpendicularsMap.subMap(segmentStart, true, segmentEnd, true);
        } else {
            overlappers =
                    overlappersMap
                            .get(segmentLevel)
                            .reversed()
                            .values()
                            .iterator();
            perpendicularsMap = perpendicularsMap.subMap(segmentEnd, true, segmentStart, true).reversed();
        }

        Iterator<Segment> perpendiculars = perpendicularsMap
                .values()
                .stream()
                .map(segmentMap -> {
                    Map.Entry<Integer, Segment> entry1 = segmentMap.floorEntry(segmentLevel);
                    Map.Entry<Integer, Segment> entry2 = segmentMap.ceilingEntry(segmentLevel);

                    if (entry1 != null) {
                        if (direction == Direction.RIGHT || direction == Direction.LEFT) {
                            return segmentLevel <= entry1.getValue().end().second() ? entry1.getValue() : null;
                        } else {
                            return segmentLevel <= entry1.getValue().end().first() ? entry1.getValue() : null;
                        }
                    } else if (entry2 != null) {
                        if (direction == Direction.RIGHT || direction == Direction.LEFT) {
                            return segmentLevel >= entry2.getValue().end().second() ? entry2.getValue() : null;
                        } else {
                            return segmentLevel >= entry2.getValue().end().first() ? entry2.getValue() : null;
                        }
                    } else {
                        return null;
                    }
                })
                .filter(Objects::nonNull)
                .iterator();

        return evenOdd(overlappers, perpendiculars, direction, a, b);
    }

    private boolean evenOdd(Iterator<Segment> overlappers, Iterator<Segment> perpendiculars, Direction direction, Pair start, Pair end) {
        Segment lastOverlapper = overlappers.hasNext() ? overlappers.next() : null;
        Segment lastPerpendicular = perpendiculars.hasNext() ? perpendiculars.next() : null;

        boolean odd = false;

        int last = direction.project(start);
        int finish = direction.project(end);

        while (last < finish) {
            while (lastOverlapper != null && lastOverlapper.start(direction) <= last) {
                last = Math.max(last, lastOverlapper.end(direction));
                lastOverlapper = overlappers.hasNext() ? overlappers.next() : null;
            }

            if (last == finish)
                break;

            while (lastPerpendicular != null && lastPerpendicular.start(direction) <= last)
                lastPerpendicular = perpendiculars.hasNext() ? perpendiculars.next() : null;

            int next;

            if (lastOverlapper != null && lastPerpendicular != null) {
                if (lastOverlapper.start(direction) <= lastPerpendicular.start(direction)) {
                    next = lastOverlapper.start(direction);
                } else {
                    next = lastPerpendicular.start(direction);
                }
            } else if (lastOverlapper != null) {
                next = lastOverlapper.start(direction);
            } else if (lastPerpendicular != null) {
                next = lastPerpendicular.start(direction);
            } else {
                next = finish;
            }

            if (odd && Math.abs(next - last) > 1)
                return false;

            odd = !odd;
            last = next;
        }

        return true;
    }

    private record Segment(
            Pair start,
            Pair end
    ) {
        public int start(Direction relativeTo) {
            return relativeTo.project(start);
        }

        public int end(Direction relativeTo) {
            return relativeTo.project(end);
        }
    }

    private enum Direction {
        RIGHT, LEFT, DOWN, UP;

        public int project(Pair point) {
            return switch (this) {
                case RIGHT -> point.first();
                case LEFT -> -point.first();
                case DOWN -> point.second();
                case UP -> -point.second();
            };
        }

        private static Direction getDirection(Pair a, Pair b) {
            if (a.first() == b.first()) {
                return a.second() <= b.second() ? DOWN : UP;
            } else if (a.second() == b.second()) {
                return a.first() <= b.first() ? RIGHT : LEFT;
            } else {
                throw new IllegalArgumentException("Unexpected line kind");
            }
        }
    }
}
