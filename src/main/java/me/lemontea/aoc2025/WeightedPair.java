package me.lemontea.aoc2025;

public record WeightedPair(int first, int second, double weight) implements Comparable<WeightedPair> {
    @Override
    public int compareTo(WeightedPair o) {
        return Double.compare(weight, o.weight);
    }
}
