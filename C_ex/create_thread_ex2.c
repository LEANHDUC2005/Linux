#include <stdio.h>
#include <pthread.h>

struct Data
{
    int start;
    int end;
    unsigned long long fact;
};

void* sum_fact(void* arg)
{
    struct Data *p = (struct Data*)(arg);
    p->fact = 1;
    for( int i = p->start; i <= p->end; i++ )
    {
        p->fact *= i;
    }
    printf("Tong giai thua cua tien trinh nay: %lld.\n", p->fact );
    pthread_exit(&p->fact);
    
}

int main(void)
{
    int n;
    printf("Nhap gia tri cua n:");
    scanf("%d", &n);

    struct Data D1 = { 1, n/2 , 1};
    struct Data D2 = { (n/2)+1 , n, 1};

    pthread_t p_thread_1, p_thread_2;

    int thr_id_1;
    int thr_id_2;

    void* result1;
    void* result2;

    thr_id_1 = pthread_create(&p_thread_1, NULL, sum_fact, &D1);
    thr_id_2 = pthread_create(&p_thread_2, NULL, sum_fact, &D2);

    pthread_join(p_thread_1, &result1);
    pthread_join(p_thread_2, &result2);

    unsigned long long total_fact = *(unsigned long long*)(result1) * *(unsigned long long*)(result2);
    printf("Tong giai thua cua n la : %lld\n", total_fact);
}