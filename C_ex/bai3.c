#include <stdio.h>
#include <string.h>
#include <ctype.h>
int digit_count = 0;
int char_low_count = 0;
int char_high_count = 0;

void process_1()
{
    FILE *f = fopen("text.txt", "r");
    if ( f == NULL ) perror("Error when opening file\n");
    else
    {
        char c;
        while( c != EOF )
        {
            c = fgetc(f);

            if ( isdigit(c) )
            digit_count++;
            else
            {
                if ( islower(c) )
                char_low_count++;
                else
                char_high_count++;
            }
        }

        fclose(f);
        printf("Ky tu so: %d\nKy tu thuong: %d\nKy tu hoa: %d\n", digit_count, char_low_count, char_high_count);   
    }
    return;
}

void process_2()
{
    FILE *f = fopen("text.txt", "r+");
    if ( f == NULL ) perror("Error when reading and writting file\n");
    else
    {
        char c;
        while( c != EOF )
        {
            c = fgetc(f);
            if ( isalpha(c) && islower(c) )
            {
                fseek(f, -1 , SEEK_CUR);
                fputc(c-32, f);
            }

        }
        fclose(f);
        printf("Success\n");
    }
    return;
}

void process_3()
{
    FILE *f = fopen("text.txt", "r+");
    if ( f == NULL ) perror("Error when reading and writting file\n");
    else
    {
        char c;
        while( c != EOF )
        {
            c = fgetc(f);
            if ( isalpha(c) && isupper(c) )
            {
               fseek(f, -1 , SEEK_CUR);
               fputc(c+32, f);
            }

        }
        fclose(f);
        printf("Success\n");
    }
    return;
}

int main(void)
{
    char i;
    printf("Bài 3: Viết ứng dụng kết hợp giữa file, phím nhấn.\n");
    printf("Nhấn phím ‘a’ để đếm bao nhiêu ký tự số, ký tự thường, ký tự hoa\n");
    printf("Nhấn phím ‘b’ để thay ký tự thường thành ký tự hoa\n");
    printf("Nhấn phím ‘c’ để thay ký tự hoa thành ký tự thường.\n");
    i = fgetc(stdin);
    while( getchar() != '\n' );
    switch(i)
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
        default:
        {
            printf("Invalid choice.\n");
            break;
        }
    }
    return 0;

}