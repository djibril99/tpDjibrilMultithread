from manager import QueueClient
from task import Task


class Boss(QueueClient):
    def __init__(self, n_tasks=10, **kwargs):
        super().__init__(**kwargs)
        self.tasks = [Task(identifier=i) for i in range(n_tasks)]

    def run(self):
        for task in self.tasks:
            self.task_queue.put(task)

        results = []
        for _ in self.tasks:
            results.append(self.result_queue.get())
        self.tasks = results


if __name__ == "__main__":
    boss = Boss(n_tasks=10)
    boss.run()
    for t in boss.tasks:
        print(f"Task {t.identifier} (size={t.size}) solved in {t.time:.4f}s")
