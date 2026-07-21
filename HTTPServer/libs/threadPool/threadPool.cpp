#include "threadPool.h"

ThreadPool::ThreadPool(size_t num_threads)
{
	for (size_t i = 0; i < num_threads; i++)
	{
		workers.emplace_back([this] {
			while (true)
			{
				std::function<void()> task;
				
				{
					std::unique_lock<std::mutex> lock(mutex);

					cv.wait(lock, [this] { return !tasks.empty() || stop; });

					if (stop && tasks.empty())
					{
						return;
					}

					task = std::move(tasks.front());
					tasks.pop();
				}

				task();
			}
			});
	}
}

void ThreadPool::enqueue(std::function<void()> task)
{
	//Limit scope of the mutex to guarantee that lock is destroyed when notify_one is called, even if function haven't finished its execution
	{
		std::unique_lock<std::mutex> lock(mutex);
		tasks.emplace(std::move(task));
	}

	cv.notify_one();
}

ThreadPool::~ThreadPool()
{
	{
		std::unique_lock<std::mutex> lock(mutex);
		stop = true;
	}

	cv.notify_all();

	for (auto& thread : workers)
	{
		if (thread.joinable())
		{
			thread.join();
		}
	}
}