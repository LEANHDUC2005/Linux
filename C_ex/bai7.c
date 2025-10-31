#include <stdio.h>
#include <signal.h>
#include <termios.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdatomic.h>
#define cols 80
#define line 24

//line = (24 - 3)/2 = 21/2 = 10
//cols = (80 - 3 * 2)/2 = 74/2 = 37
char square[3][10] = { "* * *", "*   *", "* * *" };
int y = line/2;
int x = cols/2;

pthread_mutex_t lock;

atomic_int mode_move = 0;
atomic_int prev_mode = -1;


char get_char(void)
{
	struct termios new,old;

	tcgetattr( STDIN_FILENO, &old );
	new = old;
	new.c_cflag &= ~(ICANON | ECHO);
	tcsetattr( STDIN_FILENO, TCSANOW, &new);
	char c = getchar();
	tcsetattr( STDIN_FILENO, TCSANOW, &old);
	return c;

}

void* button_read(void *arg)
{
	char c;
	printf("Sang trai nhan nut a\n");
	printf("Sang phai nhan nut d\n");
	printf("Len tren nhan nut w\n");
	printf("Xuong duoi nhan nut s\n");
	while(1)
	{
		c = get_char();
		pthread_mutex_lock(&lock);
		switch(c)
		{
		case 'a': mode_move = 1; break;
		case 'd': mode_move = 2; break;
		case 'w': mode_move = 3; break;
		case 's': mode_move = 4; break;
		case 'q': exit(1);
		}
		pthread_mutex_unlock(&lock);
	}
	pthread_exit(NULL);

}


void* led_on(void* arg)
{
	while(1)
	{
		pthread_mutex_lock(&lock);
		if ( prev_mode != mode_move )
		{
			prev_mode = mode_move;
			switch(mode_move)
			{
			case 1: if ( x > 0 ) x-- ; break;
			case 2: if ( x < cols - 5 ) x++ ; break;
			case 3: if ( y > 0 ) y-- ; break;
			case 4: if ( y < line - 3 ) y++ ; break;
			}

			printf("\033[2J\033[H");
			for(int i = 0; i < 3; i++)
			{
				printf("\033[%d;%dH%s", y+i , x, square[i]);
			}
			fflush(stdout);
		}
		mode_move = 0;
		pthread_mutex_unlock(&lock);	
		usleep(50000);

	}
	pthread_exit(NULL);

}

int main(void)
{
	pthread_t button_thr, led_thr;
	pthread_create(&button_thr, NULL, button_read, NULL);
	pthread_create(&led_thr, NULL, led_on, NULL);

	pthread_join(button_thr, NULL);
	pthread_join(led_thr, NULL);

	pthread_mutex_destroy(&lock);
	return 0;
}