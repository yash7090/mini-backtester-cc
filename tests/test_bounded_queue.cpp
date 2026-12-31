#include "bounded_queue.hpp"
#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

int failures = 0;

void check(bool ok, const char *what) {
  if (!ok) {
    std::cout << "FAILED: " << what << "\n";
    failures++;
  }
}

void test_order_and_close() {
  BoundedQueue<int> queue(3);
  queue.push(1);
  queue.push(2);
  queue.close();
  check(!queue.push(3), "push after close is refused");
  check(queue.pop() == 1, "first in, first out");
  check(queue.pop() == 2, "items left at close are still delivered");
  check(queue.pop() == std::nullopt, "closed and empty gives nullopt");
}

void test_push_waits_when_full() {
  BoundedQueue<int> queue(2);
  std::atomic<int> pushed = 0;
  std::thread producer([&] {
    for (int i = 0; i < 3; i++) {
      queue.push(i);
      pushed++;
    }
  });
  std::this_thread::sleep_for(std::chrono::milliseconds(100));
  check(pushed == 2, "third push waits while the queue is full");
  queue.pop();
  producer.join();
  check(pushed == 3, "third push finishes after a pop");
}

void test_many_threads() {
  const int per_producer = 50000;
  BoundedQueue<int> queue(16);
  std::vector<std::atomic<int>> seen(2 * per_producer);

  std::vector<std::thread> producers;
  for (int p = 0; p < 2; p++) {
    producers.emplace_back([&, p] {
      for (int i = 0; i < per_producer; i++) {
        queue.push(p * per_producer + i);
      }
    });
  }
  std::vector<std::thread> consumers;
  for (int c = 0; c < 4; c++) {
    consumers.emplace_back([&] {
      while (auto item = queue.pop()) {
        seen[*item]++;
      }
    });
  }
  for (auto &t : producers)
    t.join();
  queue.close();
  for (auto &t : consumers)
    t.join();

  bool once = true;
  for (auto &count : seen)
    once = (once && (count == 1));
  check(once, "every item is popped exactly once");
}

int main() {
  test_order_and_close();
  test_push_waits_when_full();
  test_many_threads();
  return failures == 0 ? 0 : 1;
}
