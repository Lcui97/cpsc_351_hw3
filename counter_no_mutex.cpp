#include <iostream>
#include <pthread.h>

const int NUM_THREADS = 10;
const int INCREMENTS_PER_THREAD = 100000;

int counter = 0;   // global shared variable

void* increment_func(void* arg) {
    for (int i = 0; i < INCREMENTS_PER_THREAD; ++i) {
        // No synchronization here
        counter++;
    }
    return nullptr;
}

int main() {
    pthread_t threads[NUM_THREADS];

    // Create threads
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_create(&threads[i], nullptr, increment_func, nullptr);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], nullptr);
    }

    std::cout << "Final counter value (no mutex): " << counter << std::endl;

    return 0;
}
