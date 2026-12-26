"""Check slice ranking without game data."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from army_profile import ranked, remaining


class Samples(unittest.TestCase):
    parts = {'sample.cpp': [0x6d2ed0, 1, 2, 3]}

    def test_counts_and_ties(self):
        counts, extra = ranked({'6d2ed0': 8, '2': 4, '1': 4, '3': 5}, self.parts)
        self.assertEqual(sum(counts.values()), 21)
        self.assertEqual(extra, [3, 1, 2])

    def test_edges(self):
        edges = {'1>2': 4, '1>b': 3, '2>1': 5}
        self.assertEqual(remaining(edges, {1: 7, 2: 5}, {(1, 2)}), {(1, 11): 3, (2, 1): 5})
        for invalid in ({'1>2': -1}, {'2>1': True}, {'2>1': 5}):
            with self.assertRaises(ValueError):
                remaining(invalid, {1: 7, 2: 5}, set())

    def test_invalid(self):
        for case in ({}, {'4': 2}, {'1': 0}, {'1': True}, {'1': -1}):
            with self.assertRaises(ValueError):
                ranked(case, self.parts)


if __name__ == '__main__':
    unittest.main()
