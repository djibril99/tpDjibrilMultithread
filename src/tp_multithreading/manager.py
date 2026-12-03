from multiprocessing.managers import BaseManager
from queue import Queue


class QueueManager(BaseManager):
    pass


class QueueClient:
    def __init__(self, host="localhost", port=50000, authkey=b"secret"):
        QueueManager.register("get_task_queue")
        QueueManager.register("get_result_queue")
        self.manager = QueueManager(address=(host, port), authkey=authkey)
        self.manager.connect()
        self.task_queue = self.manager.get_task_queue()
        self.result_queue = self.manager.get_result_queue()

    def get_task_queue(self):
        return self.task_queue

    def get_result_queue(self):
        return self.result_queue


if __name__ == "__main__":
    task_queue = Queue()
    result_queue = Queue()

    QueueManager.register("get_task_queue", callable=lambda: task_queue)
    QueueManager.register("get_result_queue", callable=lambda: result_queue)

    manager = QueueManager(address=("", 50000), authkey=b"secret")
    server = manager.get_server()
    server.serve_forever()
