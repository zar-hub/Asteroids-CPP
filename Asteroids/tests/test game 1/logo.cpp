#include <graphics.h>
#include <stdio.h>
#include <math.h>

#define PI 3.14159265
#define LOGO_PARTICLES 200
typedef struct _Point
{
    float x;
    float y;
} Point;
void check_oos(Point & origin, int radius){
    if(origin.x > getmaxx() + radius)
        origin.x = - radius ;

    if(origin.x < -radius)
        origin.x = getmaxx() + radius;

    if(origin.y > getmaxy() + radius)
        origin.y = -radius;

    if(origin.y < -radius)
         origin.y = getmaxy() + radius;
}



typedef struct _LogoParticle
{
    Point origin;
    int len;
    int angle;
    int speed;
    Point radius;
    int angle_move;
    int angle_speed;
    int angle_dt;
} LogoPartice;

Point LOGO_MOVE;

void screenPrinter(char *namefile)
{
    FILE *pf;
    Point a, b;
    pf = fopen(namefile, "r");
    while(!feof(pf))
    {
            fscanf(pf, "%f", &a.x);
            fscanf(pf, "%f ", &a.y);
            if(a.y == -2)
                break;
            fscanf(pf, "%f", &b.x);
            fscanf(pf, "%f ", &b.y);
            if(b.y == -2)
                break;
            line(a.x * 32 + LOGO_MOVE.x, a.y * 32 + LOGO_MOVE.y, b.x * 32 + LOGO_MOVE.x, b.y * 32 + LOGO_MOVE.y);
    }
    setfillstyle(CLOSE_DOT_FILL, RED);
     while(!feof(pf))
    {
            fscanf(pf, "%f", &a.x);
            fscanf(pf, "%f ", &a.y);
            floodfill(a.x * 32 + 1, a.y * 32 + 1, WHITE);
    }
    fclose(pf);
}

void updateLogo(float dt)
{
    static int r = 20;
    static float w  = PI;
    LOGO_MOVE.y = r * cos(w * dt);
}

int main()
{
    initwindow(1024, 768);
    LOGO_MOVE.x = 0;
    LOGO_MOVE.y = 0;
    float dt = 0;
    int i;
    LogoPartice logoParticles[LOGO_PARTICLES];
    for(i = 0; i < LOGO_PARTICLES; i++)
    {
        logoParticles[i].origin.x = rand() % 1200 - 30;
        logoParticles[i].origin.y = rand() % 900 - 50;
        logoParticles[i].angle = rand() % 7 + 40;
        logoParticles[i].speed = rand() % 90 + 5;
        logoParticles[i].len = rand() % 30;
        logoParticles[i].angle_move = 0;
        logoParticles[i].angle_dt = rand() % 30;
        logoParticles[i].angle_speed = rand() % 6 + 1;
        if(logoParticles[i].speed > 70)
        {
            logoParticles[i].radius.x = rand() % 2 + 1;
            logoParticles[i].radius.y = rand() % 2 + 1;
        }
        if(logoParticles[i].speed < 20)
        {
            logoParticles[i].radius.x =  1;
            logoParticles[i].radius.y = 1;
        }
    }
    float convRadDeg = PI / 180;
    while(1)
    {
         setlinestyle(0, 0, 4);
         screenPrinter("logo.txt");
         updateLogo(dt);
         dt += 0.02;

         //update particles
         for(i = 0; i < LOGO_PARTICLES; i++)
         {
             logoParticles[i].origin.x += cos((logoParticles[i].angle + logoParticles[i].angle_move) * convRadDeg) * logoParticles[i].speed * 0.02;
             logoParticles[i].origin.y += sin((logoParticles[i].angle + logoParticles[i].angle_move) * convRadDeg) * logoParticles[i].speed * 0.02;
             logoParticles[i].angle_move = logoParticles[i].angle_dt * cos(2 * PI / logoParticles[i].angle_speed * dt);
             check_oos(logoParticles[i].origin, 3);
         }
         //draw particles
         for(i = 0; i < LOGO_PARTICLES; i++)
         {
            fillellipse(logoParticles[i].origin.x, logoParticles[i].origin.y, logoParticles[i].radius.x , logoParticles[i].radius.y);
         }
         swapbuffers();
         cleardevice();
         Sleep(20);
    }



    closegraph();
}
