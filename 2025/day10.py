import re
import z3

from dataclasses import dataclass
from functools import reduce
from itertools import combinations
from operator import xor


@dataclass
class Machine:
    lights: bytes
    buttons: list[list[int]]
    joltages: list[int]


def bools_to_bytes(bs: list[bool]) -> bytes:
    return sum(b << i for i, b in enumerate(bs))


def indexes_to_bytes(ints: list[int]) -> bytes:
    return sum(1 << i for i in ints)


def parse(line: str) -> Machine:
    lights = bools_to_bytes([c == "#" for c in re.findall(r'\[(.*?)\]', line)[0]])
    buttons_str = re.findall(r'\((.*?)\)', line)
    buttons = [[int(i) for i in btn.split(",")] for btn in buttons_str]
    joltages = [int(i) for i in re.findall(r'\{(.*?)\}', line)[0].split(",")]
    return Machine(lights, buttons, joltages)


def min_toggles(machine: Machine) -> int:
    buttons = [indexes_to_bytes(bs) for bs in machine.buttons]
    for depth in range(len(buttons) + 1):
        toggled_buttons = combinations(buttons, depth)
        # xor operation is equivalent to toggling bits
        if any(reduce(xor, tbs, 0) == machine.lights for tbs in toggled_buttons):
            return depth


def min_presses(machine: Machine) -> int:
    buttons = [z3.Int(i) for i, _ in enumerate(machine.buttons)]
    presses = z3.Int('presses')
    o = z3.Optimize()
    # Constraints
    for button in buttons:
        o.add(button >= 0)
    # Satisfiability
    for i, joltage in enumerate(machine.joltages):
        relevant_buttons = [buttons[j] for j, b in enumerate(machine.buttons) if i in b]
        o.add(z3.Sum(relevant_buttons) == joltage)
    # Minimisation
    o.add(presses == z3.Sum(buttons))
    o.minimize(presses)
    # Assume we pass
    o.check()
    return o.model()[presses].as_long()


def task1(machines: list[Machine]) -> int:
    return sum(min_toggles(machine) for machine in machines)


def task2(machines: list[Machine]) -> int:
    return sum(min_presses(machine) for machine in machines)


def main():
    with open("input.txt") as f:
        lines = [line.strip() for line in f.readlines()]
        machines = [parse(line) for line in lines]
        print(task1(machines))
        print(task2(machines))


if __name__ == "__main__":
    main()
