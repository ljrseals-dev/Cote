"""Gates for Module 1. Runs inside the game folder.

Contract the game must meet:
  build/city_headless < inputs
  inputs: one "dx dy" per tick. Output: one JSON line per tick, tick 0 first:
  {"x": 0.0, "y": 0.0, "exit": false}
"""
import json, math, os, subprocess, sys

BIN = os.environ.get("CITY_BIN", "build/city_headless")


def play(inputs):
    p = subprocess.run([BIN], input="".join(f"{x} {y}\n" for x, y in inputs),
                       capture_output=True, text=True, timeout=60, check=True)
    rows = [json.loads(l) for l in p.stdout.splitlines() if l.strip()]
    assert len(rows) == len(inputs) + 1, "one state per tick, plus the start"
    return rows


def boots():
    play([(0, 0)] * 10)


def walls():
    for d in [(1, 0), (-1, 0), (0, 1), (0, -1)]:
        r = play([d] * 5000)
        assert math.dist((r[-1]["x"], r[-1]["y"]), (r[-2]["x"], r[-2]["y"])) < 1e-3, f"never stopped going {d}"
        xs, ys = [s["x"] for s in r], [s["y"] for s in r]
        assert max(xs) - min(xs) <= 60 and max(ys) - min(ys) <= 36, "left the 60 x 36 m world"


def route():
    # A recorded walk from spawn to exit, written by YOU after playing it
    path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "route.json")
    return json.load(open(path))


def exit():
    r = play(route())
    assert not r[0]["exit"] and r[-1]["exit"], "route did not reach the exit"
    assert not play([(0, 0)] * 10)[-1]["exit"], "exit fires without moving"


def replay():
    assert play(route()) == play(route()), "same inputs, different result"


if __name__ == "__main__":
    {"boots": boots, "walls": walls, "exit": exit, "replay": replay}[sys.argv[1]]()
