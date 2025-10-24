#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <stdatomic.h>

volatile int status = -1;
struct Data
{
    char* arr[4];
    long long delay;
};

void* button_read(void* arg)
{
    int *p = (int*)arg;
    char c;
    printf("Nhan + de tang thoi gian , Nhan - de giam thoi gian, Nhan q de ket thuc chuong trinh\n");
    c = getchar();
    while( getchar() != '\n' );
    switch(c)
    {
    case '+':
        {
            *p = 1;
            printf("Tang thoi gian\n");
            break;
        }
    case '-':
        {
            *p = 0;
            printf("Giam thoi gian\n");
            break;
        }
    case 'q':
        {
            *p = -2;
            printf("Dung chuong trinh\n");
            break;
        }
    default:
        {
            *p = -1;
            printf("Giu nguyen thoi gian\n");
            break;
        }
    }
    pthread_exit(NULL);
}

void* get_delay(void *arg)
{
    long long *p = (long long*)arg;
    switch(status)
    {
        case 1:
            {
                *p += 50000;
                break;
            }
        case 0:
            {
                *p -= 50000;
                break;
            }
        default:
            {
                break;
            }

    }

    if (*p <= 100000) *p = 100000;
    if (*p >= 5000000) *p = 5000000;
}

void* led_on(void *arg)
{
    struct Data *p = (struct Data*)arg;
    printf("%lld\n",p->delay);
    for(int i = 0; i < 4; i++)
    {
        usleep(p->delay);
        printf("%s\n", p->arr[i]);
    }


}

int main(void)
{
    struct Data d1 = { {"*", "* *", "* * *", "* * * *"}, 500000 };
    pthread_t button_thr, delay_thr, led_thr;
    int thr_id_1, thr_id_2, thr_id_3;

    while(1)
    {
        
        thr_id_1 = pthread_create( &button_thr, NULL, button_read, (void*)&status );

        thr_id_2 = pthread_create( &delay_thr , NULL, get_delay, &d1.delay);

        thr_id_3 = pthread_create( &led_thr, NULL, led_on, &d1 );

        pthread_join( delay_thr, NULL);
        pthread_join( button_thr, NULL );
        pthread_join( led_thr, NULL );

        if ( status == -2 )
            break;
    }
    return 0;
}





