#!/home/v4m3rr/Projects/wolfssl_benchmark/.venv/bin/python3

import argparse
import pandas as pd
import re

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("input",type=str,help="Input txt")
    parser.add_argument("output",type=str,help="Output file csv")
    args = parser.parse_args()

    data = []

    with open(args.input) as f:
        for line in f:
            match = re.match(r"\s*(\d+)\s+\d+\s+\d+\s+\d+\s+\S+\s+(.+)", line)

            if match:
                text, filename = match.groups()
                filename = re.sub(r"\s+\(ex.*$", "", filename.strip())
                data.append({
                    "text": int(text),
                    "filename": filename.strip()
                })

    df = pd.DataFrame(data)

    df.to_csv(args.output, index=False)

if __name__ == "__main__":
    main()
