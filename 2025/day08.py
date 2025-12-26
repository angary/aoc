def dist(xs: list[int], ys: list[int]) -> int:
    return sum((y - x) ** 2 for (x, y) in zip(xs, ys))


def in_circuit(circuits: list[set[int]], item: int) -> int:
    for i, circuit in enumerate(circuits):
        if item in circuit:
            return i
    return -1


def connect(circuits: list[set[int]], connection: list[int]):
    [a, b] = connection
    a_circuit, b_circuit = in_circuit(circuits, a), in_circuit(circuits, b)
    if a_circuit != -1 and b == -1:
        circuits[a_circuit].add(b)
    elif a_circuit == -1 and b != -1:
        circuits[b_circuit].add(a)
    elif a_circuit == b_circuit:
        return
    else:
        circuits[a_circuit] |= circuits[b_circuit]
        circuits.pop(b_circuit)


def task1(circuits: list[set[int]], dists: list[tuple[list[int], int]]) -> int:
    for connection in dists[:1000]:
        connect(circuits, connection[0])
    circuits.sort(key=lambda x: -len(x))
    return len(circuits[0]) * len(circuits[1]) * len(circuits[2])


def task2(circuits: list[set[int]], dists: list[tuple[list[int], int]], jbs: list[list[int]]) -> int:
    for connection in dists:
        connect(circuits, connection[0])
        if len(circuits) == 1:
            jb1, jb2 = jbs[connection[0][0]], jbs[connection[0][1]]
            return jb1[0] * jb2[0]


def main():
    with open("input.txt") as f:
        lines = [l.strip() for l in f.readlines()]
        jbs = [[int(i) for i in l.split(",")] for l in lines]
        n = len(jbs)

        circuits = [{i} for i in range(n)]
        dists = []
        for i, jb1 in enumerate(jbs):
            for j, jb2 in enumerate(jbs[i+1:]):
                dists.append(((i, i+1+j), dist(jb1, jb2)))
        dists.sort(key=lambda x: x[1])

        print(task1(circuits, dists))
        print(task2(circuits, dists, jbs))


if __name__ == "__main__":
    main()
