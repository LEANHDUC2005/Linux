#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <stdatomic.h>

int e = 0;


struct Data
{
	char*** square_arr;
	int square_status;
};

void* button_read(void* arg)
{
	int *p = (int*)arg;
	char c;
	printf("Nhan nut '+' de hinh vuong tang, Nhan nut '-' de hinh vuong giam, Nhan q de ket thuc\n");
	c = getchar();
	while( getchar() != '\n');
	switch(c)
	{
	case '+':
		{
			*p += 1;
			break;
		}
	case '-':
		{
			*p -= 1;
			break;
		}
	case 'q':
		{
			e = 1;
			break;
		}
	default:
		{
			break;
		}
	}
	if ( *p <= 1 ) *p = 1;
	if ( *p >= 5 ) *p = 5;
	pthread_exit(NULL);
}

void* led_square(void *arg)
{

	struct Data *p = (struct Data*)arg;
	char** square_show = p->square_arr[p->square_status - 1];
	for(int i = 0; i < p->square_status; i++)
	{
		usleep(100);
		printf("%s\n", square_show[i]);
	}
	pthread_exit(NULL);

}

int main(void)
{
	char*** square_arr = (char***)malloc(5 * sizeof(char**));

	struct Data D1;

	D1.square_arr = square_arr;
	D1.square_status = 3;

	char* square_1[1] = {"*"};
	char* square_2[2] = {"* *", "* *"};
	char* square_3[3] = {"* * *", "*   *", "* * *"};
	char* square_4[4] = {"* * * *", "*     *", "*     *", "* * * *"};
	char* square_5[5] = {"* * * * *", "*       *", "*       *", "*       *", "* * * * *"};

	D1.square_arr[0] = square_1;
	D1.square_arr[1] = square_2;
	D1.square_arr[2] = square_3;
	D1.square_arr[3] = square_4;
	D1.square_arr[4] = square_5;

	pthread_t button_thr, led_thr;
	int thr_button_id, thr_led_id;

	while(1)
	{
		thr_button_id = pthread_create(&button_thr, NULL, button_read, (void*)&D1.square_status);
		thr_led_id = pthread_create(&led_thr, NULL, led_square, (void*)&D1);

		pthread_join(button_thr, NULL);
		pthread_join(led_thr,NULL);

		if ( e == 1 ) break;
	}
	return 0;

}