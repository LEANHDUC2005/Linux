#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <termios.h>

bool e = false;
char led_arr[4];
atomic_long led_delay = 1000;
int led_mode;
int prev_delay;

char get_char(void)
{
	struct termios new, old;
	
	tcgetattr( STDIN_FILENO, &old );
	new = old;
	new.c_cflag &= ~(ICANON | ECHO);
	tcsetattr( STDIN_FILENO, TCSANOW, &new );

	char c = getchar();
	tcsetattr( STDIN_FILENO, TCSANOW, &old );

	return c;
}

void* button_read(void *arg)
{
	char c;
	printf("Nhan '+' : thoi gian tang 50ms\n");
	printf("Nhan '-' : thoi gian giam 50ms\n");
	printf("Nhan '1' : Led chay duoi\n");
	printf("Nhan '2' : Led chop tat\n");
	printf("Nhan '3' : Led sang dan\n");
	printf("Nhan 'q' : Ket thuc chuong trinh\n");
	while( e == false )
	{
		c = get_char();
	    switch(c)
	    {
			case '+' : 
			{
				printf("+!\n");
				led_delay += 50;
				break;
			}
			case '-':			
			{
				printf("-!\n");
				led_delay -= 50;
				break;
			}
			case '1':
			{
				printf("1!\n");
				led_mode = 1;
				break;
			}
			case '2':
			{
				printf("2!\n");
				led_mode = 2;
				break;
			}
			case '3':
			{
				printf("3!\n");
				led_mode = 3;
				break;
			}
			case 'q':
			{
				printf("Quit!\n");
				e = true;
				break;
			}
			default: break;
		}
		if ( led_delay <= 100 ) led_delay = 100;
		if ( led_delay >= 5000 ) led_delay = 5000;

	}
	pthread_exit(NULL);
}

void* led_action(void *arg)
{
	int run_pos = 0;
	bool blink_on = true;
	int step = 0;
	while ( !e )
	{
		if ( prev_delay != led_delay )
		{
			printf("%ld\n", led_delay);
			prev_delay = led_delay;
		}
			switch(led_mode)
		    {
				case 1: // chay duoi
				{
					// setup
					for(int i=0; i<4; i++) led_arr[i] = ' ';
					led_arr[run_pos] = '*';
					run_pos = (run_pos + 1) % 4;
					break;
				}
				case 2: // chop tat
			    {
					// setup
					blink_on = !blink_on;
					if ( blink_on ) 
					{
						for(int i=0; i<4; i++) led_arr[i] = '*';
					}
					else
					{
						for(int i=0; i<4; i++) led_arr[i] = ' ';
					}
				    break;
			    }
		        case 3: // sang dan
			    {
					// setup
					for(int i=0; i<4; i++) led_arr[i] = ( i <= step ) ? '*' : ' ';
					step += 1;
					if ( step == 4 ) step = -1;
				    break;
			    }
		    }
			printf("\r");
			for(int i=0; i<4; i++) printf("%c", led_arr[i]);
			fflush(stdout); // Ep in ngay tu buffer
			usleep(led_delay * 1000);	

	}
	pthread_exit(NULL);

}

int main(void)
{
	pthread_t button_thr, led_thr;
	int button_id , led_id;


	button_id = pthread_create(&button_thr, NULL, button_read, NULL);
	led_id = pthread_create(&led_thr, NULL , led_action, NULL);

	pthread_join(button_thr, NULL);
	pthread_join(led_thr, NULL);


	return 0;
}