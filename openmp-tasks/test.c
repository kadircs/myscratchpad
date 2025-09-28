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
            printf("Creating tasks by thread %d\n", omp_get_thread_num());

            for (int i = 0; i < 8; i++) {
                #pragma omp task
                {
                    work(i);
                }
            }
        } // implicit barrier here waits for all tasks unless nowait is used
    }

    return 0;
}

