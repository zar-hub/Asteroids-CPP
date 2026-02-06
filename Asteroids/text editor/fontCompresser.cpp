#include <stdio.h>

#define DIM 100

void reset(int *V);

int main()
{
    FILE *iF, *oF;
    char file[6], fontFile[10], point;
    file[1] = '.';
    file[2] = 't';
    file[3] = 'x';
    file[4] = 't';
    file[5] = '\0';

    printf("font file name: ");
    scanf("%s", & fontFile);

    oF = fopen(fontFile, "w");

    int i, j, V[DIM];
    for(i = 'a'; i <= 'z'; i++)
    {

        file[0] = (char)i;

        iF = fopen(file, "r");
        printf("opened %s\n ",file);

        reset(V);
        j = 1;

        while(!feof(iF))
        {
            fscanf(iF, "%c", & point);

            if(point > 47 && point < 58)
                V[j++] = (int)point - 48;
        }
        V[0] = --j;
        j = 0;
        fprintf(oF, "[%c]\n", file[0]);
        while (V[j] != -1)
        {
            printf("%d ", V[j]);
            fprintf(oF, "%d ", V[j++]);
        }
        fprintf(oF, "\n\n");
        printf("\n\n\n");
    }
    for(i = '0'; i <= '9'; i++)
    {
        file[0] = (char)i;

        iF = fopen(file, "r");
        printf("opened %s\n ",file);

        reset(V);
        j = 1;

        while(!feof(iF))
        {
            fscanf(iF, "%c", & point);

            if(point > 47 && point < 58)
                V[j++] = (int)point - 48;
        }
        V[0] = --j;
        j = 0;
        fprintf(oF, "[%c]\n", file[0]);
        while (V[j] != -1)
        {
            printf("%d ", V[j]);
            fprintf(oF, "%d ", V[j++]);
        }
        fprintf(oF, "\n\n");
        printf("\n\n\n");
    }
    fclose(iF);
    fclose(oF);
    return 0;
}


void reset(int *V)
{
    int i;
    for(i = 0; i < DIM; i++)
    {
        V[i] = -1;
    }
}
