#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <pthread.h>
#include <stdatomic.h>
#include <ctype.h>
#include <unistd.h>
#include <stdatomic.h>
#include <signal.h>

int state = 0;
pthread_mutex_t lock;

char get_char(void)
{
	struct termios old, new;
	tcgetattr( STDIN_FILENO, &old );
	new = old;
	new.c_lflag &= ~( ICANON | ECHO );
	tcsetattr( STDIN_FILENO , TCSANOW , &new );
	char c = getchar();
	tcsetattr( STDIN_FILENO , TCSANOW , &old );
	return c;

}

void process_1(void)
{
	FILE *f = fopen("/home/le-anh-duc/Documents/Linux/C_ex/input.txt", "r");
	if ( f == NULL ) 
		{
			printf("Can't open this file !\n"); 
			return;
		}

	int c;
	int count = 0;
	while( ( c = fgetc(f) ) != EOF )
	{
		if ( isdigit(c) ) count++;
	}

	printf("%d", count);
	fflush(stdout);
	fclose(f);
	return;

}

void process_2(void)
{
	FILE *f = fopen("/home/le-anh-duc/Documents/Linux/C_ex/input.txt", "r+");
	if ( f == NULL ) 
		{
			perror("Can open this file !\n");
			return;
		}

	int c;
	while( ( c = fgetc(f) ) != EOF )
	{
		if ( isdigit(c) )
		{
			fseek(f, -1, SEEK_CUR );
			fputc(' ',f);
		}
	}

	printf("Success\n");
	fclose(f);
	return;

}

void process_3(void)
{
	FILE *f = fopen("/home/le-anh-duc/Documents/Linux/C_ex/input.txt", "a+");
	if ( f == NULL )
	{
		perror("Can open this file !\n");
		return;
	} 

	int count_digit = 0;
	int count_char = 0;
	char c;

	while( ( c = fgetc )!= EOF )
	{
		c = fgetc(f);
		if ( isdigit(c) ) count_digit++;
		if ( islower(c) ) count_char++;
	}

	fprintf(f,"Tong ky tu so: %d\n Tong ky tu chu thuong: %d\n", count_digit, count_char);
	fclose(f);
	return;

}

void* get_state(void* arg)
{
	char c;
	printf("-Nhấn phím ‘a’ để xem trong file input.txt có bao nhiêu ký tự số và in lên màn hình\n");
	printf("-Nhấn phím ‘b’ để xóa ký tự số trong file input.txt(VD:  1T2oan   T oan)\n");
	printf("-Nhấn phím ‘c’ để ghi thêm vào tổng số ký tự số và ký tự chữ thường vào dòng cuối trong file input.txt\n");
	while(1)
	{
		pthread_mutex_lock(&lock);
		c = get_char();
		//while( getchar() != '\n' );
		switch(c)
		{
		case 'a':
			state = 1; break;
		case 'b':
			state = 2; break;
		case 'c':
			state = 3; break;
		case 'q':
			exit(1);
			break;
		}
		printf("state: %d", state);
		pthread_mutex_unlock(&lock);
	}
	pthread_exit(NULL);
}


void* xulyfile(void *arg)
{
	while(1)
	{
		pthread_mutex_lock(&lock);
		switch(state)
		{
		case 1: 
			{
				printf("One!\n");
				fflush(stdout);
				state = 0;
				process_1();
				break;
			}
		case 2: 
			{
				printf("Two\n");
				fflush(stdout);
				state = 0;
				process_2();
				break;
			}
		case 3:
			{
				printf("Three\n");
				fflush(stdout);
				state = 0;
				process_3();
				break;
			}
		}
		pthread_mutex_unlock(&lock);
		usleep(50000);
	}
	pthread_exit(NULL);
}

int main(void)
{
	pthread_t button_thr, process_thr;
	pthread_create( &button_thr, NULL, get_state, NULL );
	pthread_create( &process_thr, NULL, xulyfile, NULL );

	pthread_join( button_thr, NULL );
	pthread_join( process_thr, NULL );
	return 0;
}