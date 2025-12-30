from collections import deque
from functools import partial

YOU = "you"
SVR = "svr"
OUT = "out"
DAC = "dac"
FFT = "fft"

Graph = dict[str, list[str]]


def parse(lines: list[str]) -> Graph:
    return {k: v.split() for k, v in [s.split(":", 1) for s in lines]}


def topsort(graph: Graph) -> list[str]:
    nodes = set(graph) | {v for vs in graph.values() for v in vs}
    indeg = {u: 0 for u in nodes}
    for u, vs in graph.items():
        for v in vs:
            indeg[v] += 1
    q = deque([u for u in nodes if indeg[u] == 0])
    topo = []
    while q:
        u = q.popleft()
        topo.append(u)
        for v in graph.get(u, []):
            indeg[v] -= 1
            if indeg[v] == 0:
                q.append(v)
    return topo


def paths(graph: Graph, topo: list[str], src: str, dest: str) -> int:
    ways = {u: 0 for u in topo}
    ways[src] = 1
    for u in topo:
        if ways[u]:
            for v in graph.get(u, []):
                ways[v] += ways[u]
    return ways.get(dest, 0)


def task1(graph: Graph, topo: list[str]) -> int:
    return paths(graph, topo, YOU, OUT)


def task2(graph: Graph, topo: list[str]) -> int:
    p = partial(paths, graph, topo)
    dac_fft_path = p(SVR, DAC) * p(DAC, FFT) * p(FFT, OUT)
    fft_dac_path = p(SVR, FFT) * p(FFT, DAC) * p(DAC, OUT)
    return dac_fft_path + fft_dac_path


def main():
    with open("input.txt") as f:
        lines = [l.strip() for l in f.readlines()]
        graph = parse(lines)
        topo = topsort(graph)
        print(task1(graph, topo))
        print(task2(graph, topo))
    return


if __name__ == "__main__":
    main()
