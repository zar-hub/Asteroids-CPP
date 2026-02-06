#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int num, temp, i = 0;
    printf("> ");
    scanf("%d", &num);

    temp = num;

    num = 0;
    while(temp > 0){
        num += temp - temp / 10 * 10;
        temp /= 10;
        num *= 10;
        i += 1;
    }
    num /= 10;


   for(i; i > 0; i--)
   {
        printf("%d\n",num - num / 10 * 10 );
        num /= 10;
   }


    return 0;
}
