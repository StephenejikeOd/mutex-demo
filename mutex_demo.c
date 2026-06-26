#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define INCREMENTS_PER_THREAD 100000

// Shared resources
long long counter = 0;

// STEP 1: Declare the pthread_mutex_t variable
pthread_mutex_t lock;

// STEP 4 TOGGLE: Change this to 1 for WITH mutex, or 0 for WITHOUT mutex
#define USE_MUTEX 1 

// Thread function
void* increment_counter(void* arg) {
    for (int i = 0; i < INCREMENTS_PER_THREAD; i++) {
        
        // STEP 3: Protect the counter with pthread_mutex_lock
        if (USE_MUTEX) {
            pthread_mutex_lock(&lock);
        }
        
        // The Critical Section
        counter++; 
        
        // STEP 3: Unlock after the modification is done
        if (USE_MUTEX) {
            pthread_mutex_unlock(&lock);
        }
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];

    // STEP 1: Initialize the pthread_mutex_t variable
    if (pthread_mutex_init(&lock, NULL) != 0) {
        printf("Mutex initialization failed.\n");
        return 1;
    }

    printf("--- Configuration ---\n");
    printf("Mutex Protection: %s\n", USE_MUTEX ? "ENABLED" : "DISABLED");
    printf("Expected Final Value: %d\n", NUM_THREADS * INCREMENTS_PER_THREAD);
    printf("---------------------\n");

    // STEP 2: Create multiple threads that increment the shared counter
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, increment_counter, NULL) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Wait for all threads to finish execution
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // STEP 4 & 5: Output results for comparison
    printf("Actual Final Value:   %lld\n", counter);

    if (counter != (NUM_THREADS * INCREMENTS_PER_THREAD)) {
        printf("Result: INCORRECT (Race condition occurred!)\n");
    } else {
        printf("Result: CORRECT (Mutual exclusion successful!)\n");
    }

    // Clean up the mutex
    pthread_mutex_destroy(&lock);

    return 0;
}