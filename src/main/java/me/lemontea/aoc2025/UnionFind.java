package me.lemontea.aoc2025;

public final class UnionFind {
    private final int[] nodes;
    private final int[] sizes;
    private final int[] ranks;

    public UnionFind(int n) {
        this.nodes = new int[n];
        this.sizes = new int[n];
        this.ranks = new int[n];

        for (int i = 0; i < n; i++) {
            this.nodes[i] = i;
            this.sizes[i] = 1;
            this.ranks[i] = 0;
        }
    }

    public int size(int node) {
        return this.sizes[find(node)];
    }

    public int find(int node) {
        if (node == this.nodes[node])
            return node;

        return (this.nodes[node] = find(this.nodes[node]));
    }

    public boolean union(int node1, int node2) {
        int root1 = find(node1);
        int root2 = find(node2);

        if (root1 == root2)
            return false;

        if (this.ranks[root1] >= this.ranks[root2]) {
            this.nodes[root2] = root1;
            this.sizes[root1] += this.sizes[root2];
            if (this.ranks[root1] == this.ranks[root2])
                this.ranks[root1]++;
        } else {
            this.nodes[root1] = root2;
            this.sizes[root2] += this.sizes[root1];
        }

        return true;
    }
}
