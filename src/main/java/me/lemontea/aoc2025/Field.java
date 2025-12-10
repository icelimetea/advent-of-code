package me.lemontea.aoc2025;

import java.util.Arrays;
import java.util.List;

public final class Field {
    private final int height;
    private final int width;

    private final char[] buf;

    public Field(List<String> rows) {
        this.height = rows.size();
        this.width = rows.getFirst().length();

        this.buf = new char[this.height * this.width];

        for (int i = 0; i < this.height; i++)
            System.arraycopy(rows.get(i).toCharArray(), 0, buf, this.width * i, this.width);
    }

    public Field(int height, int width, char empty) {
        this.height = height;
        this.width = width;

        this.buf = new char[this.height * this.width];

        Arrays.fill(this.buf, empty);
    }

    private int indexFor(int i, int j) {
        if (i < 0 || i >= this.height || j < 0 || j >= this.width)
            throw new IndexOutOfBoundsException("Cell coordinates are out of bounds");

        return this.width * i + j;
    }

    public int getHeight() {
        return height;
    }

    public int getWidth() {
        return width;
    }

    public char get(int i, int j) {
        return buf[indexFor(i, j)];
    }

    public void set(int i, int j, char val) {
        buf[indexFor(i, j)] = val;
    }

    @Override
    public String toString() {
        StringBuilder builder = new StringBuilder();

        for (int i = 0; i < this.height; i++)
            builder.append(buf, this.width * i, this.width).append('\n');

        return builder.toString();
    }
}
