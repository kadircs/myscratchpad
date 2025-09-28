! ftn -openmp test.f90
program omp_tasks_example
    use omp_lib
    implicit none
    integer :: i

    call omp_set_num_threads(4)

    !$omp parallel
        !$omp single
            print *, "Creating tasks by thread", omp_get_thread_num()

            !$omp task
                print *, "Task 2 executed by thread", omp_get_thread_num()
                call burn()
                print *, "Task 2 ended", omp_get_thread_num()
            !$omp end task
            !$omp task
                print *, "Task 5 executed by thread", omp_get_thread_num()
                call burn()
                print *, "Task 5 ended", omp_get_thread_num()
            !$omp end task
        !$omp end single
    !$omp end parallel

contains 

    subroutine burn()
        integer :: k,l
        real(8) :: sum

        sum = 0.0d0
        do k = 1, 500000000
            do l = 1, 500000000
                sum = sum + 1.0d-9 * k + 1.0d-9 * l
            end do
        end do
        print *, sum
    end subroutine burn

end program omp_tasks_example

