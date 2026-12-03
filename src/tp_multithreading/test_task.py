import unittest
import numpy as np
from task import Task


class TestTask(unittest.TestCase):
    def test_solve(self):
        t =Task(size=10)
        t.work()
        np.testing.assert_allclose(t.a @ t.x ,t.b)

if __name__=="__main__":
    unittest.main()
