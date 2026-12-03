from manager import QueueClient


class Minion(QueueClient):
    def __init__(self, **kwargs):
        super().__init__(**kwargs)
        self.task = None

    def run(self):
        while True:
            self.task = self.task_queue.get()
            self.task.work()
            self.result_queue.put(self.task)


if __name__ == "__main__":
    minion = Minion()
    minion.run()
