#!/usr/bin/python3
"""Module that counts keyword occurrences in hot Reddit article titles."""

import requests


def count_words(subreddit, word_list, after=None, counts=None):
    """Recursively count keyword occurrences in hot Reddit post titles.

    Args:
        subreddit (str): Name of the subreddit to query.
        word_list (list of str): List of case-insensitive keywords to count.
        after (str, optional): Reddit pagination token for the next page of
            results. Defaults to None.
        counts (dict, optional): Dictionary accumulating lowercase keyword
            counts across recursive calls. Defaults to None.
    """
    if counts is None:
        counts = {}

        for word in word_list:
            word = word.lower()
            counts[word] = 0

    url = "https://www.reddit.com/r/{}/hot.json".format(subreddit)

    headers = {
        "User-Agent": "Mozilla/5.0 (Reddit keyword counter)"
    }

    params = {"limit": 100}

    if after:
        params["after"] = after

    try:
        response = requests.get(
            url,
            headers=headers,
            params=params,
            allow_redirects=False
        )
    except requests.RequestException:
        return

    if response.status_code != 200:
        return

    try:
        data = response.json().get("data", {})
        posts = data.get("children", [])
    except (ValueError, AttributeError):
        return

    if not posts:
        return

    for post in posts:
        title = post.get("data", {}).get("title", "").lower()

        # Split titles into words using spaces
        words = title.split()

        for word in counts:
            counts[word] += words.count(word)

    # Get the pagination cursor
    after = data.get("after")

    # Recursively fetch the next page
    if after:
        count_words(subreddit, word_list, after, counts)
    else:
        # Sort by descending count, then alphabetical order
        sorted_counts = sorted(
            counts.items(),
            key=lambda item: (-item[1], item[0])
        )

        for word, count in sorted_counts:
            if count > 0:
                print("{}: {}".format(word, count))
