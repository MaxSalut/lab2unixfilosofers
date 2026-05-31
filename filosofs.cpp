#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <chrono>
#include <random>
using namespace std;

constexpr int N = 5;
constexpr int MEALS = 5;

mutex forks[N];
mutex cout_mutex;
int meals_eaten[N] = {0};

void log(int id, const string& msg) {
    lock_guard<std::mutex> lock(cout_mutex);
    cout << "Philosopher " << id << ": " << msg << '\n';
}

void philosopher(int id) {
    mt19937 rng(id * 1000 + random_device{}());
    uniform_int_distribution<int> delay(100, 500);

    int left = id;
    int right = (id + 1) % N;

    for (int i = 0; i < MEALS; ++i) {
        log(id, "thinks");
        this_thread::sleep_for(chrono::milliseconds(delay(rng)));

        log(id, "is hungry, reaching for forks "
                + to_string(left) + " and " + to_string(right));

        {
            scoped_lock lock(forks[left], forks[right]);

            log(id, "acquired forks " + to_string(left)
                    + " and " + to_string(right));

            meals_eaten[id]++;
            log(id, "EATS (meal " + to_string(meals_eaten[id])
                    + " of " + to_string(MEALS) + ") using forks "
                    + to_string(left) + " and " + to_string(right));
            this_thread::sleep_for(chrono::milliseconds(delay(rng)));
        }

        log(id, "released forks " + to_string(left)
                + " and " + to_string(right));
    }

    log(id, ">>> FULL, finished all meals <<<");
}

int main() {
    vector<thread> threads;
    threads.reserve(N);

    for (int i = 0; i < N; ++i)
        threads.emplace_back(philosopher, i);

    for (auto& t : threads) t.join();

    cout << "\n=== FINAL STATS ===\n";
    int total = 0;
    for (int i = 0; i < N; ++i) {
        cout << "Philosopher " << i << ": ate " << meals_eaten[i] << " times\n";
        total += meals_eaten[i];
    }
    cout << "Total meals: " << total << " (expected " << N * MEALS << ")\n";
