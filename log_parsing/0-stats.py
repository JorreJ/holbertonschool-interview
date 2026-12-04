#!/usr/bin/python3
"""Script that reads log lines from standard input and computes metrics."""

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
    valid_codes = ("200", "301", "400", "401", "403", "404", "405", "500")
    line_count = 0

    try:
        for line in sys.stdin:
            parts = line.split()

            if len(parts) < 2:
                continue

            # 1. Toujours récupérer la taille du fichier (dernier élément)
            try:
                total_size += int(parts[-1])
            except ValueError:
                continue

            # 2. Compter le code statut uniquement s'il est valide
            # (avant-dernier élément)
            status = parts[-2]
            if status in valid_codes:
                code = int(status)
                status_codes[code] = status_codes.get(code, 0) + 1

            line_count += 1
            if line_count % 10 == 0:
                print_stats(total_size, status_codes)

        if line_count % 10 != 0 or line_count == 0:
            print_stats(total_size, status_codes)

    except KeyboardInterrupt:
        print_stats(total_size, status_codes)
        raise


if __name__ == "__main__":
    main()
