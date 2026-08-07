#!/usr/bin/python3
"""
UTF-8 validation
"""


def validUTF8(data):
    """
    Determines if a data set represents valid UTF-8 encoding

    Args:
        data: list of integers representing bytes

    Returns:
        True if valid UTF-8, False otherwise
    """

    bytes_needed = 0

    for number in data:
        # Only keep the 8 least significant bits
        byte = number & 0xFF

        if bytes_needed == 0:
            # 1 byte character: 0xxxxxxx
            if byte >> 7 == 0:
                continue

            # 2 bytes character: 110xxxxx
            elif byte >> 5 == 0b110:
                bytes_needed = 1

            # 3 bytes character: 1110xxxx
            elif byte >> 4 == 0b1110:
                bytes_needed = 2

            # 4 bytes character: 11110xxx
            elif byte >> 3 == 0b11110:
                bytes_needed = 3

            else:
                return False

        else:
            # Continuation byte must be 10xxxxxx
            if byte >> 6 != 0b10:
                return False

            bytes_needed -= 1

    # If bytes are still expected, sequence is incomplete
    return bytes_needed == 0
