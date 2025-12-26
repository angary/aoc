from shapely.geometry import Polygon

Point = tuple[int, int]


def area(a: Point, b: Point) -> int:
    return (1 + abs(a[0] - b[0])) * (1 + abs(a[1] - b[1]))


def task1(points: list[Point]) -> int:
    max_area = 0
    for i, p1 in enumerate(points):
        for p2 in points[i+1:]:
            max_area = max(max_area, area(p1, p2))
    return max_area


def task2(points: list[Point]) -> int:
    # TODO: Complete without using shapely
    polygon = Polygon(points)
    areas = []
    for i, p1 in enumerate(points):
        for p2 in points[i+1:]:
            areas.append((area(p1, p2), p1, p2))
    for a, p1, p2 in sorted(areas, reverse=True):
        if polygon.contains(Polygon([p1, (p1[0], p2[1]), p2, (p2[0], p1[1])])):
            return a


def main():
    with open("input.txt") as f:
        coords = [tuple(map(int, l.strip().split(","))) for l in f.readlines()]
        print(task1(coords))
        print(task2(coords))


if __name__ == "__main__":
    main()
