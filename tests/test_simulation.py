"""Integration checks against executables built from this repository."""
import math
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BUILD = Path(sys.argv.pop(1)).resolve()
FLOATS = struct.Struct("=6f")


class SimulationTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.directory = Path(self.tmp.name)

    def run_simulation(self, executable, data, *args):
        source = self.directory / "input.bin"
        source.write_bytes(data)
        with source.open("rb") as input_file:
            return subprocess.run([str(BUILD / executable), *args], stdin=input_file,
                                  stdout=subprocess.PIPE, stderr=subprocess.PIPE)

    def test_sequential_and_parallel_agree(self):
        data = (FLOATS.pack(-1, 0, 0, 0, 0, 0) +
                FLOATS.pack(1, 0, 0, 0, 0, 0))
        sequential = self.run_simulation("nbody.exe", data)
        self.assertEqual(sequential.returncode, 0, sequential.stderr)
        baseline = struct.unpack("=12f", sequential.stdout)
        self.assertTrue(all(math.isfinite(value) for value in baseline))
        for threads in ("1", "2", "4"):
            parallel = self.run_simulation("nbody_parallel.exe", data, threads)
            self.assertEqual(parallel.returncode, 0, parallel.stderr)
            for a, b in zip(baseline, struct.unpack("=12f", parallel.stdout)):
                self.assertAlmostEqual(a, b, delta=1e-6)
        self.assertGreater(baseline[0], -1)
        self.assertLess(baseline[6], 1)

    def test_invalid_inputs_are_rejected(self):
        for name in ("nbody.exe", "nbody_parallel.exe"):
            for data in (b"", b"x", FLOATS.pack(0, 0, 0, 0, 0, 0) + b"x"):
                self.assertNotEqual(self.run_simulation(name, data).returncode, 0)
        for threads in ("0", "-1", "bad", "2x"):
            self.assertNotEqual(self.run_simulation(
                "nbody_parallel.exe", FLOATS.pack(0, 0, 0, 0, 0, 0), threads
            ).returncode, 0)

    def test_course_dataset(self):
        data = (ROOT / "C/dataset_4096").read_bytes()
        sequential = self.run_simulation("nbody.exe", data)
        parallel = self.run_simulation("nbody_parallel.exe", data, "4")
        self.assertEqual(sequential.returncode, 0, sequential.stderr)
        self.assertEqual(parallel.returncode, 0, parallel.stderr)
        self.assertEqual(len(sequential.stdout), len(data))
        self.assertEqual(len(parallel.stdout), len(data))
        first = self.directory / "sequential.bin"
        second = self.directory / "parallel.bin"
        first.write_bytes(sequential.stdout)
        second.write_bytes(parallel.stdout)
        comparison = subprocess.run(
            [sys.executable, str(ROOT / "C/compare.py"), str(first), str(second), "1e-6"],
            capture_output=True
        )
        self.assertEqual(comparison.returncode, 0, comparison.stdout + comparison.stderr)

    def test_comparators_reject_bad_data(self):
        good = self.directory / "good.bin"
        bad = self.directory / "bad.bin"
        good.write_bytes(FLOATS.pack(1, 2, 3, 4, 5, 6))
        for payload in (b"x", FLOATS.pack(float("nan"), 2, 3, 4, 5, 6),
                        FLOATS.pack(1, 2, 3, 4, 5, 7)):
            bad.write_bytes(payload)
            c_result = subprocess.run([str(BUILD / "compare_output.exe"),
                                       str(good), str(bad)], capture_output=True)
            py_result = subprocess.run([sys.executable, str(ROOT / "C/compare.py"),
                                        str(good), str(bad), "1e-6"], capture_output=True)
            self.assertNotEqual(c_result.returncode, 0)
            self.assertNotEqual(py_result.returncode, 0)
        for command in ([str(BUILD / "compare_output.exe"), str(good), str(good)],
                        [sys.executable, str(ROOT / "C/compare.py"),
                         str(good), str(good), "1e-6"]):
            self.assertEqual(subprocess.run(command, capture_output=True).returncode, 0)


if __name__ == "__main__":
    unittest.main()
