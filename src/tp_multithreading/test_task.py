import unittest
import numpy as np
from .task import Task


class TestTask(unittest.TestCase):
    def test_solve(self):
        t = Task(size=10)
        t.work()
        np.testing.assert_allclose(t.a @ t.x, t.b)

    def test_json_equality(self):
        a = Task(size=10)
        txt = a.to_json()
        b = Task.from_json(txt)
        self.assertEqual(a, b)


if __name__ == "__main__":
    unittest.main()
