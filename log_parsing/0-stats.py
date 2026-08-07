#!/usr/bin/python3
"""Module that reads stdin line by line and computes log metrics."""

import re
import sys


def print_stats(total_size, status_codes):
    """Print current log statistics.

    Args:
        total_size (int): Accumulated file size from logs.
        status_codes (dict): Dictionary mapping status codes to their counts.
    """
    print("File size: {}".format(total_size))

    for code in sorted(status_codes):
        print("{}: {}".format(code, status_codes[code]))


def main():
    """Parse log entries from standard input and report statistics."""
    total_size = 0
    status_codes = {}
    valid_lines = 0

    codes = [
        200,
        301,
        400,
        401,
        403,
        404,
        405,
        500
    ]

    for code in codes:
        status_codes[code] = 0

    try:
        for line in sys.stdin:
            match = re.match(
                r'^\S+ - \[.*\] "GET /projects/260 HTTP/1\.1" '
                r'(\d+) (\d+)$',
                line.strip()
            )

            if match is None:
                continue

            status = int(match.group(1))
            size = int(match.group(2))

            total_size += size

            if status in status_codes:
                status_codes[status] += 1

            valid_lines += 1

            if valid_lines % 10 == 0:
                print_stats(total_size, {
                    k: v for k, v in status_codes.items()
                    if v != 0
                })

    except KeyboardInterrupt:
        print_stats(total_size, {
            k: v for k, v in status_codes.items()
            if v != 0
        })

    else:
        print_stats(
            total_size,
            {
                k: v for k, v in status_codes.items()
                if v != 0
            }
        )


if __name__ == "__main__":
    main()
