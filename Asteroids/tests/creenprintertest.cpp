#include <stdio.h>
#include <graphics.h>

int main()
{
    FILE *pf;
    initwindow(1024, 768);
    POINT a, b;
    int scale = 32;

    pf = fopen("lost.txt", "r");
    while(!feof(pf))
    {
            fscanf(pf, "%d", &a.x);
            fscanf(pf, "%d ", &a.y);
            if(a.y == -2)
                break;
            fscanf(pf, "%d", &b.x);
            fscanf(pf, "%d ", &b.y);
            if(b.y == -2)
                break;
            line(a.x * scale, a.y * scale, b.x * scale, b.y * scale);
    }
    setfillstyle(CLOSE_DOT_FILL, RED);
     while(!feof(pf))
    {
            fscanf(pf, "%d", &a.x);
            fscanf(pf, "%d ", &a.y);
            floodfill(a.x * scale + 1, a.y * scale + 1, WHITE);
    }
    delay(6000);
    fclose(pf);
    closegraph();
}
