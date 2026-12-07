#!/usr/bin/env python3

import argparse
import serial
import sys
import time

MARKER1 = b"END MAIN"
MARKER2 =b"CPU halted"

def reset_chip(ser):
    ser.dtr = False
    ser.rts = True
    time.sleep(0.1)
    ser.rts = False
    time.sleep(0.1)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("-p", "--port", required=True, 
                        help="Serial port, e.g. /dev/ttyUSB0")
    parser.add_argument("-b", "--baud", type=int, default=115200, 
                        help="Baud rate (default: 115200)")
    args = parser.parse_args()

    ser = serial.Serial(args.port, args.baud, timeout=5)
    reset_chip(ser)

    while True:
        line = ser.readline()
        if not line:
            continue
        sys.stdout.buffer.write(line)
        sys.stdout.buffer.flush()

        if MARKER1 in line:
            break
        if MARKER2 in line:
            break


if __name__ == "__main__":
    main()
