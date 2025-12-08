package me.lemontea.aoc2025;

public final class UnionFind {
    private final int[] nodes;
    private final int[] sizes;
    private final int[] ranks;

    public UnionFind(int n) {
        nodes = new int[n];
        sizes = new int[n];
        ranks = new int[n];

        for (int i = 0; i < n; i++) {
            nodes[i] = i;
            sizes[i] = 1;
            ranks[i] = 0;
        }
    }

    public int size(int node) {
        return sizes[find(node)];
    }

    public int find(int node) {
        if (node == nodes[node])
            return node;

        return (nodes[node] = find(nodes[node]));
    }

    public boolean union(int node1, int node2) {
        int root1 = find(node1);
        int root2 = find(node2);

        if (root1 == root2)
            return false;

        if (ranks[root1] >= ranks[root2]) {
            nodes[root2] = root1;
            sizes[root1] += sizes[root2];
            if (ranks[root1] == ranks[root2])
                ranks[root1]++;
        } else {
            nodes[root1] = root2;
            sizes[root2] += sizes[root1];
        }

        return true;
    }
}
