#include <stdio.h>
#include <pthread.h>

/*
arr[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}
tao 2 luong de tinh tong 2 mang
Luong 1 : tinh nua dau
Luong 2 : tinh nua sau
*/
struct Data
{
    int *arr;
    int start;
    int end;
    int sum;

};

void* sumArray(void *arg)
{
    struct Data *p = (struct Data*)(arg);
    p->sum = 0;
    for(int i = p->start; i < p->end; i++)
    {
        p->sum += p->arr[i];
    }
    printf("Tong cua phan nay la %d.\n", p->sum);
}
int main(void)
{
    pthread_t p_thread_1, p_thread_2;

    int thr_id_1;
    int thr_id_2;

    int arr[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int arrSize = sizeof(arr)/sizeof(arr[0]);
    
    struct Data D1 = {arr, 0, arrSize/2 , 0};
    struct Data D2 = {arr, arrSize/2 , arrSize , 0};

    thr_id_1 = pthread_create(&p_thread_1, NULL, sumArray, &D1);
    thr_id_1 = pthread_create(&p_thread_2, NULL , sumArray, &D2);

    pthread_join(p_thread_1, NULL);
    pthread_join(p_thread_2, NULL);

    int total_sum = D1.sum + D2.sum;
    printf("Tong cua mang arr la %d.\n", total_sum);
    return 0;

}


