#include <stdio.h>
#include <graphics.h>
#include <time.h>


#define PARTICLES_NUM 10
#define PARTICLES_MAX_RADIUS 2
#define PARTICLES_MAX_VELOCITY 200
#define REFRESH_RATE 60
#define PARTICLES_LIFE_TIME 1;

typedef struct _Point
{
    float x;
    float y;
}Point;

typedef struct _Particles_
{
    Point pos;
    Point radius;
    Point velocity;
}_Particles;


class ClassParticles
{
private:
    _Particles particles[PARTICLES_NUM];
    float lifeTime;
    bool active;
public:
    spawnParticles(int, int);
    void updateParticles(double);
    void drawParticles();
};

ClassParticles::spawnParticles(int x, int y)
{
    int i;
    lifeTime = PARTICLES_LIFE_TIME;
    active = true;
    for(i = 0; i < PARTICLES_NUM; i++)
    {
        particles[i].pos.x = x;
        particles[i].pos.y = y;
        particles[i].radius.x = rand() % PARTICLES_MAX_RADIUS +1;
        particles[i].radius.y = rand() % PARTICLES_MAX_RADIUS +1;
        particles[i].velocity.x = rand() % PARTICLES_MAX_VELOCITY - PARTICLES_MAX_VELOCITY / 2;
        particles[i].velocity.y = rand() % PARTICLES_MAX_VELOCITY - PARTICLES_MAX_VELOCITY / 2;
    }
}

void ClassParticles::updateParticles(double dt)
{
    int i;
    lifeTime -= dt;

    if(lifeTime <= 0)
        active = false;
    if(active)
    for(i = 0; i < PARTICLES_NUM; i++)
    {
        particles[i].pos.x += (particles[i].velocity.x * dt);
        particles[i].pos.y += (particles[i].velocity.y * dt);
    }
}

void ClassParticles::drawParticles()
{
    int i;
    if(active)
    for(i = 0; i < PARTICLES_NUM; i++)
    {
        fillellipse(particles[i].pos.x, particles[i].pos.y, particles[i].radius.x, particles[i].radius.y); //qui posso divertirmi
    }
}

int main()
{
    time_t t;
    srand((unsigned) time(&t));

    initwindow(300, 300, "particles");

    clock_t t_start, t_end;

    ClassParticles Particles;
    Particles.spawnParticles(150, 150);

    double dt = 0;
    double time = 0;
    t_start = clock();
    t_end = clock();
    while(1)
    {
        dt = difftime(t_end, t_start) / CLOCKS_PER_SEC;
        time += dt;
        t_start = clock();
        Particles.updateParticles(dt);
        if(time >= 1 / 60)
        {
            cleardevice();
            Particles.drawParticles();
            time = 0;
        }
        t_end = clock();
    }

    closegraph();
    return 0;
}
