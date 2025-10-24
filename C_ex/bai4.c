#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <stdatomic.h>

/* Shared flag for adjusting delay: 1 = decrease, 0 = increase, -1 = no change */
volatile sig_atomic_t flag = -1;

struct Data
{
    char* arr[10];
    int arrSize;
    double delay; /* use double for better precision */
};

/* Read a single choice from stdin and set the flag accordingly. Return NULL on exit. */
void* choice(void* data)
{
    int c;
    printf("Enter '+' to speed up, '-' to slow down, or 'q' to quit:\n");
    c = getchar();
    /* consume remaining input until newline */
    while (c != '\n' && c != EOF) {
        int tmp = getchar();
        if (tmp == EOF) break;
        if (tmp == '\n') break;
    }

    if (c == '+') {
        flag = 1;
    } else if (c == '-') {
        flag = 0;
    } else if (c == 'q') {
        /* signal termination to main via flag = -2 */
        flag = -2;
    } else {
        printf("Invalid Choice.\n");
    }

    return NULL;
}

/* Continuously adjust the delay value based on the global flag. */
void* delay_thread(void* data)
{
    double *p = (double*)(data);
    while (1) {
        if (flag == 0) {
            *p += 0.05;
        } else if (flag == 1) {
            *p -= 0.05;
        } else if (flag == -2) {
            /* termination requested */
            break;
        }

        if (*p < 0.01) *p = 0.01; /* lower bound */
        if (*p > 5.0) *p = 5.0;   /* upper bound to avoid too long sleeps */

        usleep((unsigned int)(100000)); /* check ~10 times/sec */
    }
    return NULL;
}

void* LED(void *arg)
{
    struct Data *q = (struct Data*)(arg);
    for (int i = 0; i < q->arrSize; i++) {
        /* use usleep for sub-second delays */
        usleep((unsigned int)(q->delay * 1000000));
        printf("%s\n", q->arr[i]);
    }
    return NULL;
}

int main(void)
{
    char arr[10][30]   = {"*",
                          "* *",
                          "* * *",
                          "* * * * *",
                          "* * * * * *",
                          "* * * * * * *",
                          "* * * * * * * *",
                          "* * * * * * * * *",
                          "* * * * * * * * * *",
                          "* * * * * * * * * * *"};
    struct Data D1;
    for (int i = 0 ; i < 10; i++ ) {
        D1.arr[i] = arr[i];
    }
    D1.arrSize = 10;
    D1.delay = 0.5;

    pthread_t p_LED, p_delay, p_choice;
    int ret;

    /* create the delay thread once */
    ret = pthread_create(&p_delay, NULL, delay_thread, (void*)&D1.delay);
    if (ret != 0) {
        perror("pthread_create delay_thread");
        return 1;
    }

    while (1) {
        /* start LED thread */
        ret = pthread_create(&p_LED, NULL, LED, (void*)&D1);
        if (ret != 0) {
            perror("pthread_create LED");
            break;
        }

        /* start choice thread to get one user input */
        ret = pthread_create(&p_choice, NULL, choice, NULL );
        if (ret != 0) {
            perror("pthread_create choice");
            pthread_join(p_LED, NULL);
            break;
        }

        pthread_join(p_LED, NULL);
        pthread_join(p_choice, NULL);

        if (flag == -2) {
            /* user requested quit */
            break;
        }
    }

    /* request delay thread to exit and join it */
    flag = -2;
    pthread_join(p_delay, NULL);

    return 0;
}
