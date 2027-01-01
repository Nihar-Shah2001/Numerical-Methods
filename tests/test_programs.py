"""End-to-end tests: run each program on a small input and check what it prints.

CTest passes the folder that holds the programs in PROGRAM_DIR.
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
    """Runs programs in a temporary folder."""

    def setUp(self) -> None:
        """Create the temporary folder."""
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.folder = Path(temporary.name)

    def run_program(self, name: str, stdin: str = "", examples: str = "", status: int = 0) -> str:
        """Run a program, optionally on example files, and return what it printed."""
        if examples:
            shutil.copytree(EXAMPLES / examples, self.folder, dirs_exist_ok=True)
        suffix = ".exe" if os.name == "nt" else ""
        result = subprocess.run(
            [str(Path(os.environ["PROGRAM_DIR"]) / (name + suffix))],
            input=stdin,
            cwd=self.folder,
            capture_output=True,
            text=True,
            timeout=60,
            check=False,
        )
        self.assertEqual(result.returncode, status, result.stderr)
        return result.stderr if status else result.stdout

    def number(self, pattern: str, text: str) -> float:
        """Return the number at the # in a pattern."""
        found = re.search(pattern.replace("#", f"({NUMBER})"), text)
        self.assertIsNotNone(found, f"{pattern!r} not found in:\n{text}")
        return float(found[1])


class NumericalMethodsTest(ProgramTest):
    """Tests of the numerical methods."""

    def test_bisection(self) -> None:
        """The program asks for another interval until it brackets a root."""
        output = self.run_program("bisection", "0.0001\n4\n5\n2\n5\n")
        self.assertIn("Please enter another interval", output)
        self.assertAlmostEqual(self.number("equation is: #", output), 3, delta=1e-4)

    def test_collatz(self) -> None:
        """The output matches the included file."""
        self.run_program("collatz")
        name = "Collatzfile.txt"
        expected = (EXAMPLES / "numerical-methods" / name).read_text(encoding="utf-8")
        self.assertEqual((self.folder / name).read_text(encoding="utf-8"), expected)

    def test_fourier_series(self) -> None:
        """|sin x| is 2/pi - 4/(3 pi) cos 2x - ..."""
        output = self.run_program("fourier_series", f"2\n0\n{2 * math.pi}\n")
        self.assertAlmostEqual(self.number(r"f\(x\) = #", output), 2 / math.pi, places=5)
        cosine = self.number(r"# cos\(2x\)", output)
        self.assertAlmostEqual(cosine, -4 / (3 * math.pi), places=5)

    def test_harmonic_analysis(self) -> None:
        """Samples of 1 + 2 cos x give those coefficients."""
        points = "0 3\n90 1\n180 -1\n270 1\n"
        output = self.run_program("harmonic_analysis", "1\n4\n" + points)
        self.assertAlmostEqual(self.number("y = #", output), 1, places=5)
        self.assertAlmostEqual(self.number(r"# cos\(1x\)", output), 2, places=5)


class ModelFittingTest(ProgramTest):
    """Tests of the model fitting programs."""

    def run_example(self, name: str) -> str:
        """Run a program on its example input."""
        path = EXAMPLES / "model-fitting" / f"{name}_input.txt"
        return self.run_program(name, path.read_text(encoding="utf-8"), "model-fitting")

    def test_grid_search(self) -> None:
        """The search finds the parameters behind the example data."""
        output = self.run_example("grid_search")
        for name, expected in {"B": 1, "C": 2.5, "D": 1, "E": 0.5, "F": 1.5}.items():
            self.assertAlmostEqual(self.number(f"\n{name} = #", output), expected)

    def test_genetic_algorithm(self) -> None:
        """The run is random, so only check that the result is within the bounds."""
        output = self.run_example("genetic_algorithm")
        bounds = {"B": (0.5, 1.5), "C": (2, 3), "D": (0.5, 1.5), "E": (0, 1), "F": (1, 2)}
        for name, (lower, upper) in bounds.items():
            value = self.number(f"\n{name} = #", output)
            self.assertTrue(lower <= value <= upper, f"{name} = {value}")
        self.assertEqual(len(output.split("each data point:")[1].split()), 9)


class DecisionMakingTest(ProgramTest):
    """Tests of the decision making programs."""

    def check_example(self, name: str, pattern: str, expected: float) -> None:
        """Run a program on the example and check the winner and its rating."""
        self.run_program(name, "3 4\n", "decision-making")
        results = (self.folder / "Results.txt").read_text(encoding="utf-8")
        self.assertEqual(self.number("Best alternative: #", results), 3)
        self.assertAlmostEqual(self.number(pattern, results), expected, places=5)

    def test_topsis(self) -> None:
        """Alternative 3 wins the example."""
        self.check_example("topsis", "Closeness of alternative 3: #", 0.646213)

    def test_promethee(self) -> None:
        """Alternative 3 wins the example."""
        self.check_example("promethee", "Net flow of alternative 3: #", 0.075)


class ErrorTest(ProgramTest):
    """Tests of how the programs handle bad input."""

    def test_reports_errors(self) -> None:
        """Each problem ends the program with a message and status 1."""
        cases = [
            ("bisection", "x", "expected a number"),
            ("fourier_series", "0", "expected a positive number"),
            ("grid_search", "3", "cannot open Data.txt"),
        ]
        for name, stdin, message in cases:
            with self.subTest(name):
                self.assertIn(message, self.run_program(name, stdin, status=1))

    def test_reports_missing_data(self) -> None:
        """Asking for more alternatives than the file holds is an error."""
        error = self.run_program("topsis", "3 5\n", "decision-making", status=1)
        self.assertIn("a score is missing", error)

    def test_reports_an_unwritable_file(self) -> None:
        """A folder in the way of the output file is an error."""
        (self.folder / "Collatzfile.txt").mkdir()
        self.assertIn("cannot write", self.run_program("collatz", status=1))


if __name__ == "__main__":
    unittest.main()
