#include <stdio.h>
#include <string.h>
int count = 0;
void process_1(void)
{
	FILE *f = fopen("input.txt","r");
	if ( f == NULL ) perror("Error when fopening file\n");
	else
	{
		char c;
		while( c != EOF )
		{
			c = getc(f);
			if ( c == 'a')
				count++;
		}
		printf("Count of a: %d\n", count);
		fclose(f);
	}
	return;
}

void process_2(void)
{
	FILE *f = fopen("input.txt", "r+");
	if ( f == NULL ) perror("Error when fopening file\n");
	else
	{
		char c;
		while(c != EOF)
		{
			c = fgetc(f);
			if ( c == 'a')
			{
				fseek(f, -1, SEEK_CUR);
				fputc('A',f);
			}
		}
		fclose(f);
	}
	return;
}

void process_3(void)
{
	FILE *f = fopen("input.txt", "a");
	if ( f == NULL ) perror("Error when fopening file\n");
	else
	{
		fputs("The end", f);
		fclose(f);
	}
	return;
}

int main(void)
{
	while(1)
	{
	      char choice;
              printf("Nhấn ‘a’ để xem trong file input.txt có bao nhiêu ký tự  ‘a’ hiển thị lên màn hình\n");	      
              printf("Nhấn ‘b’ để đổi tất cả ký tự ‘a’ thành ‘A’ trong file input.txt\n");
              printf("Nhấn nút ‘c’ ghi thêm vào c file input.txt số ký tự a\n");
              scanf("%c", &choice);
              while(getchar()!='\n');	
	      switch(choice)
	      {
	      	case 'a':
	              {
	      		process_1();
	      		break;
	      	}
	      	case 'b':
	      	{
	      		process_2();
	      		break;
	      	}
	      	case 'c':
	      	{
	      		process_3();
	      		break;
	      	}
	      	case '0':
	      	{
	      		return 0;
	      	}
	      	default:
	      	{
	      		printf("Invalid\n");
	      		break;
	      	}
	      }
	}
}

