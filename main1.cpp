#include <iostream>
#include <thread>
#include <random>
#include <vector>
#include <chrono>
#include <mutex>
#include <algorithm>

#include "condition_variable_custom.h"


c_condition_variable simple_cv;

std::mutex mtx;

bool ready = false;


void worker(int id)
{
	std::unique_lock<std::mutex> lock(mtx);


	std::cout << "Thread # " << id << " is waiting...\n";
	simple_cv.wait(lock, [] {return ready; });

	std::cout << "Thread # " << id << " woke up! (Ready is true)\n";
}

void set_ready_and_notify()
{

	std::this_thread::sleep_for(std::chrono::milliseconds(500));

	std::cout << "\nSetting ready to true and notifying...\n";

	{
		std::lock_guard<std::mutex> lock(mtx);
		ready = true;
	}


	simple_cv.notify_all();


	std::cout << "Notification sent.\n\n";
}

int main()
{
	const int num_workers = 5;
	std::vector<std::thread> workers;

	for (int i = 1; i <= num_workers; ++i)
	{
		workers.emplace_back(worker, i);
	}

	std::thread notifier(set_ready_and_notify);

	notifier.join();
	for (auto& th : workers)
	{
		th.join();
	}

	std::cout << "\nAll threads finished.\n";

	return 0;
}