#include <print>
#include <threadning/threadning.h>

int main() {
    // Create a thread pool with 4 worker threads.
    threadning::ThreadPool pool(4);

    // Submit a task that returns a value.
    threadning::Future<int> fut1 = pool.submit([]() {
        return 42;
    });

    // Submit a void task.
    threadning::Future<void> fut2 = pool.submit([]() {
        std::print("Task executed asynchronously\n");
    });

    // Wait for the results.
    std::print("Result: {}\n", fut1.get());
    fut2.get();

    return 0;
}
