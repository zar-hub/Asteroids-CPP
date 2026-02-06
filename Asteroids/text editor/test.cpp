#include <stdio.h>
#include <graphics.h>

#define SPACE 70
FILE *plog;
POINT font[36][15];
void drawletter(char ch, POINT coord, int scale);
void drawWord(char *word, POINT coord, int scale);

int main()
{

    plog=fopen("log.txt","w");
    int i, j, num, x;

    char ch;
    for(i = 0; i < 36; i++) //<---
        for(j = 0; j < 15; j++)
        {
            font[i][j].x = -1;
            font[i][j].y = -1;
        }
    FILE *pf;

    pf = fopen("font.txt", "r");
    for(i = 0; i < 36; i++) //<----
    {
        fprintf(plog,"\n\ncarattere %d\n",i);
        while(ch != ']')
        {
            fscanf(pf, "%c", &ch);
            fprintf(plog,"%c",ch);
        }
        ch = '\0';
        fscanf(pf, "%d", &num);
        fprintf(plog,"%d      ",num);
        for(j = 0; j < (num / 2); j++)
        {
            fscanf(pf, "%d", &x);
            font[i][j].x = x;
            fprintf(plog,"%d",x);
            fscanf(pf, "%d ", &x);
            font[i][j].y = x;
            fprintf(plog,"%d ",x);
        }
    }
    fclose(pf);
    initwindow(800, 600);
    POINT origin;
    origin.x = 0;
    origin.y = 0;
    drawWord("a0123456789", origin, 7);
    delay(2000);

    closegraph();
}

void drawletter(char ch, POINT coord, int scale)
{
    int letter, i;
    if(ch >= '0' && ch <= '9') //<---
    {
            letter = 26 + (int)ch - '0';
            printf("%d", letter);
    }

    else
        letter = (int)ch - 97;
    i = 0;
    while(font[letter][i].x != -1 && font[letter][i].x != -1)
    {
        line(font[letter][i].x * scale + coord.x, font[letter][i].y * scale  + coord.y, font[letter][i + 1].x * scale  + coord.x, font[letter][i + 1].y * scale  + coord.y);
        i += 2;
    }
}

void drawWord(char *word, POINT coord, int scale)
{
    char ch;
    int i = 0;
    while(word[i] != '\0')
    {
        drawletter(word[i++], coord, scale);
        coord.x += SPACE;
    }
}
