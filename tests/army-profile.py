"""Check slice ranking without game data."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from army_profile import ranked


class Samples(unittest.TestCase):
    parts = {'sample.cpp': [0x6d2ed0, 1, 2, 3]}

    def test_counts_and_ties(self):
        counts, extra = ranked({'6d2ed0': 8, '2': 4, '1': 4, '3': 5}, self.parts)
        self.assertEqual(sum(counts.values()), 21)
        self.assertEqual(extra, [3, 1, 2])

    def test_invalid(self):
        for case in ({}, {'4': 2}, {'1': 0}, {'1': True}, {'1': -1}):
            with self.assertRaises(ValueError):
                ranked(case, self.parts)


if __name__ == '__main__':
    unittest.main()
