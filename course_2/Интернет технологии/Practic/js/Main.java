package org.example;

import java.io.*;
import java.util.*;

public class Main {
    static class Edge {
        int to;
        int id;
        Edge(int to, int id) { this.to = to; this.id = id; }
    }

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n = fs.nextInt();
        int m = fs.nextInt();

        int[] eu = new int[m];
        int[] ev = new int[m];
        ArrayList<Edge>[] g = new ArrayList[n + 1];
        for (int i = 1; i <= n; i++) g[i] = new ArrayList<>();

        for (int i = 0; i < m; i++) {
            int a = fs.nextInt();
            int b = fs.nextInt();
            eu[i] = a;
            ev[i] = b;
            g[a].add(new Edge(b, i));
            g[b].add(new Edge(a, i));
        }

        boolean[] visited = new boolean[n + 1];
        boolean[] used_edge = new boolean[m];
        int[] out_parity = new int[n + 1];
        int[] from = new int[m];
        int[] to = new int[m];

        for (int start = 1; start <= n; start++) {
            if (visited[start]) continue;

            class Frame { int node, parent, parent_edge, idx; Frame(int node, int parent, int parentEdge, int idx) {
                this.node=node;
                this.parent=parent;
                this.parent_edge =parentEdge;
                this.idx=idx; } }
            Deque<Frame> stack = new ArrayDeque<>();

            int comp_edge_count = 0;

            visited[start] = true;
            stack.push(new Frame(start, -1, -1, 0));

            while (!stack.isEmpty()) {
                Frame f = stack.peek();
                int u = f.node;

                if (f.idx < g[u].size()) {
                    Edge e = g[u].get(f.idx++);
                    int v = e.to;
                    int id = e.id;
                    if (used_edge[id]) {
                        continue;
                    }
                    used_edge[id] = true;
                    comp_edge_count++;

                    if (!visited[v]) {
                        visited[v] = true;
                        stack.push(new Frame(v, u, id, 0));
                    } else {
                        from[id] = u;
                        to[id] = v;
                        out_parity[u] ^= 1;
                    }
                } else {
                    stack.pop();
                    if (f.parent_edge != -1) {
                        int id = f.parent_edge;
                        int child = f.node;
                        int parent = f.parent;
                        if ((out_parity[child] & 1) == 1) {
                            from[id] = child;
                            to[id] = parent;
                            out_parity[child] ^= 1;
                        } else {
                            from[id] = parent;
                            to[id] = child;
                            out_parity[parent] ^= 1;
                        }
                    }
                }
            } 

            if ((comp_edge_count & 1) == 1) {
                System.out.println(-1);
                return;
            }
        }

        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < m; i++) {
            sb.append(from[i]).append(' ').append(to[i]).append('\n');
        }
        System.out.print(sb.toString());
    }

    static class FastScanner {
        private final InputStream in;
        private final byte[] buffer = new byte[1 << 16];
        private int ptr = 0, len = 0;
        FastScanner(InputStream is) { in = is; }
        private int read() throws IOException {
            if (ptr >= len) {
                len = in.read(buffer);
                ptr = 0;
                if (len <= 0) return -1;
            }
            return buffer[ptr++];
        }
        int nextInt() throws IOException {
            int c;
            while ((c = read()) <= ' ') { if (c == -1) return Integer.MIN_VALUE; }
            int sign = 1;
            if (c == '-') { sign = -1; c = read(); }
            int val = 0;
            while (c > ' ') {
                val = val * 10 + (c - '0');
                c = read();
            }
            return val * sign;
        }
    }
}
