#!/home/v4m3rr/Projects/wolfssl_benchmark/.venv/bin/python3

import argparse
import pandas as pd

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("input",type=str,help="Input csv")
    parser.add_argument("mem",type=str,help="Memory input csv")
    parser.add_argument("output",type=str,help="Output file csv")
    args = parser.parse_args()

    df_mem = pd.read_csv(args.mem)
    df_mem = df_mem.drop(columns=["ops/sec","stack_bytes"], errors="ignore")

    df = pd.read_csv(args.input)
    df = pd.merge(df, df_mem, on="Algorithm", how="left")

    df.to_csv(args.output,index=False, float_format="%.3f")

if __name__ == "__main__":
    main()
