#!/home/v4m3rr/Projects/wolfssl_benchmark/.venv/bin/python3

import argparse
import sys
import pandas as pd
from pathlib import Path

OPS = {
    "sign": ["sign", "decap"],
    "verify": ["verify", "encap"],
}

def gen_csv(df, ops):
    df = df.copy()

    df = df[df["ops"].isin(ops)]
    df = df.drop(columns=["ops"])

    df = df.sort_values(by="avg_time_us", ascending=True)

    return df


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument(
        "input",
        nargs="?",
        default="-",
        help="Input CSV file (default: stdin)"
    )
    parser.add_argument(
        "-o", "--output",
        help="Output CSV file (default: stdout for single operation)"
    )
    parser.add_argument(
        "-O", "--operation",
        choices=["sign", "verify", "both"],
        default="both"
    )

    args = parser.parse_args()

    source = sys.stdin if args.input == "-" else args.input
    df = pd.read_csv(source)

    if args.operation == "both":
        if args.output:
            parser.error("--output cannot be used with both operations")

        prefix = Path(args.input).stem if args.input != "-" else "benchmark"

        for name, ops in OPS.items():
            result = gen_csv(df, ops)
            result.to_csv(f"{prefix}_{name}.csv", index=False)

    else:
        result = gen_csv(df, OPS[args.operation])

        if args.output:
            result.to_csv(args.output, index=False)
        else:
            result.to_csv(sys.stdout, index=False)


if __name__ == "__main__":
    main()
