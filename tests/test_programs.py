"""Runs each program on a small input and checks what it prints.

CTest runs one class per program and passes the executable in PROGRAM.
Numbers are compared with a tolerance, because long double differs between platforms.
"""

import math
import os
import re
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

EXAMPLES = Path(__file__).resolve().parent.parent / "examples"
NUMBER = r"[-+]?\d+(?:\.\d+)?(?:e[-+]?\d+)?"


class ProgramTest(unittest.TestCase):
    """Runs the program in a temporary folder that holds a copy of the example files."""

    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.folder = Path(temporary.name)

    def run_program(self, stdin="", examples=None, status=0):
        if examples:
            shutil.copytree(EXAMPLES / examples, self.folder, dirs_exist_ok=True)
        result = subprocess.run(
            [os.environ["PROGRAM"]],
            input=stdin,
            cwd=self.folder,
            capture_output=True,
            text=True,
            timeout=240,
            check=False,
        )
        self.assertEqual(result.returncode, status, result.stderr)
        return result.stdout

    def numbers(self, pattern, text):
        """Every number that `pattern` captures, where # stands for a number."""
        found = re.findall(pattern.replace("#", f"({NUMBER})"), text)
        self.assertTrue(found, f"{pattern!r} not found in:\n{text}")
        return [float(value) for value in found]


class bisection(ProgramTest):
    def test_finds_the_root(self):
        output = self.run_program("0.0001\n2\n5\n")
        self.assertAlmostEqual(self.numbers("equation is: #", output)[0], 3, delta=2e-4)

    def test_accepts_a_reversed_interval(self):
        output = self.run_program("0.0001\n5\n2\n")
        self.assertAlmostEqual(self.numbers("equation is: #", output)[0], 3, delta=2e-4)

    def test_asks_again_when_the_sign_does_not_change(self):
        output = self.run_program("0.0001\n4\n5\n-1\n1\n")
        self.assertIn("Please enter other values", output)
        self.assertAlmostEqual(self.numbers("equation is: #", output)[0], 0, delta=2e-4)


class collatz(ProgramTest):
    def test_writes_the_included_output(self):
        self.run_program()
        name = "Collatzfile.txt"
        written = (self.folder / name).read_text()
        self.assertEqual(written, (EXAMPLES / "numerical-methods" / name).read_text())
        self.assertIn("\n27 111\n", written)


class fourier_series(ProgramTest):
    def test_rectified_sine(self):
        # |sin x| on [0, pi] is 2/pi - 4/(3 pi) cos 2x - ...
        output = self.run_program(f"1\n0\n{math.pi}\n")
        self.assertAlmostEqual(self.numbers(r"f\(x\) = #", output)[0], 2 / math.pi, places=4)
        self.assertAlmostEqual(self.numbers(r"#cos\(2x\)", output)[0], -4 / (3 * math.pi), places=4)
        self.assertAlmostEqual(self.numbers(r"#sin\(2x\)", output)[0], 0, places=4)


class harmonic_analysis(ProgramTest):
    def test_recovers_known_coefficients(self):
        # y = 1 + 2 cos x + 3 sin 2x, every 45 degrees.
        points = []
        for degrees in range(0, 360, 45):
            x = math.radians(degrees)
            points.append(f"{degrees} {1 + 2 * math.cos(x) + 3 * math.sin(2 * x):.12f}")
        output = self.run_program("2\n8\n" + "\n".join(points) + "\n")
        series = output[output.index(" y = ") :]
        self.assertAlmostEqual(self.numbers("y = #", series)[0], 1, places=5)
        for actual, expected in zip(self.numbers(r"\+ #cos", series), [2, 0]):
            self.assertAlmostEqual(actual, expected, places=5)
        for actual, expected in zip(self.numbers(r"\+ #sin", series), [0, 3]):
            self.assertAlmostEqual(actual, expected, places=5)


class grid_search(ProgramTest):
    def test_recovers_the_parameters_behind_the_example_data(self):
        stdin = (EXAMPLES / "model-fitting" / "grid_search_input.txt").read_text()
        output = self.run_program(stdin, "model-fitting")
        for name, expected in {"B": 1, "C": 2.5, "D": 1, "E": 0.5, "F": 1.5}.items():
            self.assertAlmostEqual(self.numbers(f"{name} = #", output)[0], expected, places=6)


class genetic_algorithm(ProgramTest):
    def test_reports_a_consistent_result_within_the_bounds(self):
        # The run is seeded from the clock, so check properties instead of values.
        stdin = (EXAMPLES / "model-fitting" / "genetic_algorithm_input.txt").read_text()
        output = self.run_program(stdin, "model-fitting")
        bounds = {"B": (0.5, 1.5), "C": (2, 3), "D": (0.5, 1.5), "E": (0, 1), "F": (1, 2)}
        for name, (lower, upper) in bounds.items():
            value = self.numbers(f"\n {name} = #", output)[0]
            self.assertTrue(lower <= value <= upper, f"{name} = {value}")
        minimum = self.numbers("minimum error is: #", output)[0]
        recomputed = float(output.split()[-1])
        self.assertTrue(math.isclose(minimum, recomputed, rel_tol=1e-4))
        self.assertEqual(len(self.numbers("%error = #", output)), 9)

    def test_rejects_an_odd_population(self):
        stdin = "9\n8\n0.5 1.5\n2 3\n0.5 1.5\n0 1\n1 2\n5\n2\n"
        output = self.run_program(stdin, "model-fitting", status=1)
        self.assertIn("must be a positive even number", output)


class topsis(ProgramTest):
    def test_ranks_the_example(self):
        self.run_program("3 4\n", "decision-making")
        results = (self.folder / "Results.txt").read_text()
        self.assertEqual(self.numbers("Alternative no. #", results), [3])
        self.assertAlmostEqual(self.numbers("values is: #", results)[0], 0.646213, places=5)
        self.assertEqual(len(self.numbers(r"Criteria no. \d+ is: #", results)), 4)


class promethee(ProgramTest):
    def test_ranks_the_example(self):
        self.run_program("3 4\n", "decision-making")
        results = (self.folder / "Results.txt").read_text()
        self.assertEqual(self.numbers("is of number: #", results), [3])
        self.assertAlmostEqual(self.numbers("value is: #", results)[0], 0.075, places=5)
        flows = self.numbers(r"number \d+ is: #", results)
        self.assertEqual(len(flows), 4)
        self.assertAlmostEqual(sum(flows), 0, places=5)


if __name__ == "__main__":
    unittest.main()
