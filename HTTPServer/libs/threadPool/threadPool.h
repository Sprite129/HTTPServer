#pragma once
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <functional>
#include <cstdint>

class ThreadPool
{
private:
	std::vector<std::thread> workers;
	std::mutex mutex;
	std::condition_variable cv;
	std::queue<std::function<void()>> tasks;
	bool stop = false;
public:
	ThreadPool(size_t num_threads = std::thread::hardware_concurrency());

	void enqueue(std::function<void()> task);

	~ThreadPool();

	//Ban constructor copying ( meaning ThreadPool pool2(pool1) )
	ThreadPool(ThreadPool&) = delete;
	ThreadPool(const ThreadPool&) = delete;
	
	//Ban pool1 = pool2 and pool = std::move(other_move)
	ThreadPool& operator=(ThreadPool&&) = delete;
	ThreadPool& operator=(const ThreadPool&) = delete;
};