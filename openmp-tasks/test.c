/*
 * cc -openmp test.c
 */
#include <stdio.h>
#include <omp.h>

void work(int id) {
    printf("Task %d executed by thread %d\n", id, omp_get_thread_num());
}

int main() {
    // Number of threads for parallel region
    omp_set_num_threads(4);

#pragma omp parallel
    {
#pragma omp single   // Only one thread creates tasks
        {
#pragma omp task
            {
                work(5);
            }
#pragma omp task
            {
                work(8);
            }
        }
    }

    return 0;
}

