#!/usr/bin/python3
"""Script that reads log lines from standard input and computes metrics."""

import re
import sys


def print_stats(total_size, status_codes):
    """Print the accumulated file size and status code counts.

    Args:
        total_size (int): Total size of processed responses in bytes.
        status_codes (dict): Dictionary mapping HTTP status codes (int) to
            their occurrence counts (int).
    """
    print("File size: {}".format(total_size))
    for code in sorted(status_codes):
        print("{}: {}".format(code, status_codes[code]))


def main():
    """Read log lines from stdin and output aggregated metrics."""
    total_size = 0
    status_codes = {}
    line_count = 0

    pattern = re.compile(
        r'^\d{1,3}(?:\.\d{1,3}){3} - \[.*?\] '
        r'"GET /projects/260 HTTP/1\.1" '
        r'(\d+) (\d+)$'
    )

    try:
        for line in sys.stdin:
            match = pattern.match(line.strip())

            if not match:
                continue

            status = int(match.group(1))
            size = int(match.group(2))

            if status not in (200, 301, 400, 401, 403, 404, 405, 500):
                continue

            total_size += size
            status_codes[status] = status_codes.get(status, 0) + 1
            line_count += 1

            if line_count % 10 == 0:
                print_stats(total_size, status_codes)

        # Afficher les statistiques restantes à la fin de stdin
        if line_count % 10 != 0 or line_count == 0:
            print_stats(total_size, status_codes)

    except KeyboardInterrupt:
        print_stats(total_size, status_codes)


if __name__ == "__main__":
    main()
