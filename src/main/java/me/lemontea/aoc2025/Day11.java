import static java.lang.IO.println;
import static java.lang.IO.readln;

void main() {
    Map<String, List<String>> graph = new HashMap<>();

    String line;

    while (!(line = readln()).isEmpty()) {
        String[] nodeSpec = line.split(":", 2);

        String src = nodeSpec[0];
        String[] dst = nodeSpec[1].strip().split("\\s+");

        graph.put(src, List.of(dst));
    }

    println(dfs(new HashMap<>(), graph, List.of("dac", "fft"), "svr", "out", 0));
}

long dfs(Map<DpState, Long> dp, Map<String, List<String>> graph, List<String> passes, String src, String dst, int passesMask) {
    if (src.equals(dst)) {
        int m = (1 << passes.size()) - 1;
        return (passesMask & m) == m ? 1 : 0;
    }

    int passIdx = passes.indexOf(src);
    if (passIdx != -1)
        passesMask |= (1 << passIdx);

    DpState dpKey = new DpState(src, passesMask);
    Long precomputed = dp.get(dpKey);

    if (precomputed != null)
        return precomputed;

    long result = 0;

    for (String neighbour : graph.getOrDefault(src, List.of()))
        result += dfs(dp, graph, passes, neighbour, dst, passesMask);

    dp.put(dpKey, result);

    return result;
}

record DpState(String node, int passes) {}