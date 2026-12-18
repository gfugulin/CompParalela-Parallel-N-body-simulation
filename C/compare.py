"""Compare native float32 N-body output records."""
import argparse
import math
import struct
import sys
from pathlib import Path

RECORD = struct.Struct("=6f")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("first", type=Path)
    parser.add_argument("second", type=Path)
    parser.add_argument("tolerance", type=float)
    args = parser.parse_args()
    if not math.isfinite(args.tolerance) or args.tolerance < 0:
        parser.error("tolerance must be finite and non-negative")
    try:
        left, right = args.first.read_bytes(), args.second.read_bytes()
        if not left or len(left) != len(right) or len(left) % RECORD.size:
            raise ValueError("files must have equal, nonzero, complete records")
        maximum = 0.0
        for a, b in zip(struct.iter_unpack("=f", left), struct.iter_unpack("=f", right)):
            if not math.isfinite(a[0]) or not math.isfinite(b[0]):
                raise ValueError("non-finite value in output")
            maximum = max(maximum, abs(a[0] - b[0]))
        print(f"Maximum absolute difference: {maximum:.9g}")
        return int(maximum > args.tolerance)
    except (OSError, ValueError) as exc:
        print(f"Comparison failed: {exc}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
