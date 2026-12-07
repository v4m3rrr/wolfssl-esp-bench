#!/home/v4m3rr/Projects/wolfssl_benchmark/.venv/bin/python3

import argparse
import pandas as pd

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("input",type=str,help="Input csv file")
    parser.add_argument("output",type=str,help="Output csv file")
    args = parser.parse_args()

    df = pd.read_csv(args.input)
    print(df)


if __name__ == "__main__":
    main()
