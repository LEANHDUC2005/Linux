#include <stdio.h>
#include <string.h>
int count = 0;
void nhan_a(void)
{
	FILE *f = fopen("text.txt", "w");
	if ( f == NULL )
		printf("Khong tao duoc file!\n");
	else
	{
		count++;
		fprintf(f , "Count of a: %d\n", count);
		fclose(f);
	}
	return;
}

void nhan_b(void)
{
	printf("Count of a: %d\n", count);
	return;
}

void nhan_c(void)
{
        count = 0;
	printf("Count of a: %d\n", count);
	return;
}

int main(void)
{
	while(1)
	{

        	char choose;
		printf("Choose your option ( Press '0' to end program ):\n");
	        printf("1.Press a:\n");
	        printf("2.Press b:\n");
	        printf("3.Press c:\n");
	        scanf("%c", &choose);
                while(getchar()!='\n');
                
	        switch(choose)
	        {
	        	case 'a':
	        		{
	        			nhan_a();
	        			break;
	        		}
	        	case 'b':
	        		{
	        			nhan_b();
	        			break;
	        		}
	       		case 'c':
	        		{
	        			nhan_c();
	        			break;
	        		}
			case '0':
				{
					return 0;
					break;
				}
			default:
	        	{
	        		printf("Invalid choice\n");
				break;
	        	}
	        }
	}	
}	


