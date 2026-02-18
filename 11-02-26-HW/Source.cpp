#include <iostream>
#include <thread>
#include <mutex>
#include <Windows.h>
#include <condition_variable>
#include <fstream>

using std::cout;
using std::mutex;
using std::condition_variable;

mutex mtx;
condition_variable cv;

const int N = 50;
int data[N] = {};
bool finished = false;
int index = 0;
void Producer()
{
	std::lock_guard<mutex> lock(mtx);
	std::ifstream input("input.txt");
	for (int i = 0; i < N; i++)
	{
		input >> data[i]; // Потік 1 читає число
		cv.notify_one(); // Потік 1 відправляє сигнал іншому потоку
	}
	input.close();
	finished = true; // Потік 1 повідомляє всі очікувані потоки про завершення роботи
}

void Consumer()
{
	std::unique_lock<mutex> lock(mtx);
	for (int i = 0; i < N; i++)
	{
		while (!finished) {
			cv.wait(lock); // Потік 2 чекає появи нових чисел
		}
		cout << data[i] * data[i] << std::endl; // Потік 2 виводить квадрат числа
	}


}

int main()
{
	std::thread t1(Producer);
	std::thread t2(Consumer);

	t1.join();
	t2.join();

}
