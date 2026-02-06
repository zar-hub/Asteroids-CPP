#include <graphics.h>
#include <stdio.h>



#define POINT_DIM 4
#define SPACE 32
#define DIM 1000

void grid();
void drawPoint(POINT *V, POINT mouse, int i);
void reset(POINT *V);
void savepoints(char *filename, POINT *V);
void setFillPoint(POINT *V, POINT mouse, int i);

int main()
{
    POINT mouse;
    POINT V[DIM];
    char ch;
    char filename[10];
    int i;
    bool canDraw = true, exit = false, filling = false;


    START:
    reset(V);
    exit = false;
    //system("CLS");
    fflush(stdin);
    printf("file name: ");
    scanf("%s",&filename);
    printf("press s for saving\npress x to return in the menu\npress c to clear\npress f for filling (not reversible)");

    initwindow(1024, 768, "text editor", 0, 0);
    cleardevice();
    setlinestyle(1, 0, 1);
    grid();

    i = 0;
    while(!exit)
    {
        GetCursorPos(&mouse);
        if((GetKeyState(VK_LBUTTON) & 0x8000) && canDraw)
        {
            if(!filling)
            {
                drawPoint(V, mouse, i++);

            }
            else
            {
                setFillPoint(V, mouse, i++);
            }
            canDraw = false;
        }
        if(!canDraw)
        {
            canDraw = true;
            delay(300);
        }
        if(GetKeyState('C') & 0x8000)
        {
            i = 0;
            reset(V);
            cleardevice();
            setlinestyle(1, 0, 1);
            grid();
        }
        if(GetKeyState('S') & 0x8000)
        {
            savepoints(filename, V);
            exit = true;
        }
        if(GetKeyState('X') & 0x8000)
            exit = true;
        if(GetKeyState('F') & 0x8000 && !filling)
        {
            filling = true;
            V[i].x = -2;
            V[i].y = -2;
            i ++;
        }



    }
    closegraph();
    goto START;
    EXIT:
    return 0;
}

void grid()
{
    int i;
    for(i = 0; i < getmaxy(); i += SPACE)
        line(0, i, getmaxx(), i);
    for(i = 0; i < getmaxx(); i += SPACE)
        line(i, 0, i, getmaxy());
}
void drawPoint(POINT *V, POINT mouse, int i)
{
    if(mouse.x % SPACE < SPACE / 2)
        V[i].x = (mouse.x - (mouse.x % SPACE)) / SPACE;
    else
        V[i].x = (mouse.x - (mouse.x % SPACE) + SPACE) / SPACE;
    if((mouse.y - 25) % SPACE < SPACE / 2)
        V[i].y = (mouse.y - 25 - ((mouse.y - 25) % SPACE)) / SPACE;
    else
        V[i].y = (mouse.y - 25 - ((mouse.y - 25) % SPACE) + SPACE) / SPACE;
    fillellipse(V[i].x * SPACE, V[i].y * SPACE, POINT_DIM, POINT_DIM);
    if(i % 2 == 1 && i != 0)
            {
                setlinestyle(0, 0, 1);
                line(V[i].x * SPACE, V[i].y * SPACE, V[i-1].x * SPACE, V[i-1].y * SPACE);
            }
}

void setFillPoint(POINT *V, POINT mouse, int i)
{
    if(mouse.x % SPACE < SPACE / 2)
        V[i].x = (mouse.x - (mouse.x % SPACE)) / SPACE;
    else
        V[i].x = (mouse.x - (mouse.x % SPACE) + SPACE) / SPACE;
    if((mouse.y - 25) % SPACE < SPACE / 2)
        V[i].y = (mouse.y - 25 - ((mouse.y - 25) % SPACE)) / SPACE;
    else
        V[i].y = (mouse.y - 25 - ((mouse.y - 25) % SPACE) + SPACE) / SPACE;
    setcolor(RED);
    setfillstyle(1,RED);
    fillellipse(V[i].x * SPACE, V[i].y * SPACE, POINT_DIM, POINT_DIM);
}

void reset(POINT *V)
{
    int i;
    for(i = 0; i < DIM; i++)
    {
        V[i].x = -1;
        V[i].y = -1;
    }
}

void savepoints(char *filename, POINT *V)
{
    FILE* pf;
    printf("saving...\nfile: %s\n", filename);
    pf = fopen(filename, "w");
    int i = 0;
    while(V[i].x != -1)
    {
    printf("%d %d\n",V[i].x, V[i].y);
       fprintf(pf,"%d %d\n",V[i].x, V[i].y);
       i++;
    }
    fclose(pf);
}
