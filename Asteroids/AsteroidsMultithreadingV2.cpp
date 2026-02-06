#include <graphics.h>
#include <iostream>
#include <cstdlib>
#include <pthread.h>
#include "asteroids.h"
#include <dos.h>
#include <math.h>
#include <stdio.h>
#include <time.h>
#include "libzplay.h"

using namespace libZPlay;
ZPlay *fire = CreateZPlay();
ZPlay *largeExplosion = CreateZPlay();
ZPlay *mediumExplosion = CreateZPlay();
ZPlay *smallExplosion = CreateZPlay();
ZPlay *thrusterSound = CreateZPlay();

Point POINT_NULL;

int main()
{
    //initializes random numbers
    time_t t;
    srand((unsigned) time(&t));

    //set point null
    POINT_NULL.x = 0;
    POINT_NULL.y = 0;

    //initialize sounds
    fire->OpenFile("bin\\sound\\fire.wav", sfAutodetect);
    largeExplosion->OpenFile("bin\\sound\\bangLarge.wav", sfAutodetect);
    mediumExplosion->OpenFile("bin\\sound\\bangMedium.wav", sfAutodetect);
    smallExplosion->OpenFile("bin\\sound\\bangSmall.wav", sfAutodetect);
    thrusterSound->OpenFile("bin\\sound\\thrust.wav", sfAutodetect);

    //initialize screen
    initwindow(SCREEN_X, SCREEN_Y, "Asteroids.exe", 0, 0, true, true);
    setactivepage(0);
    setvisualpage(1);

    //set major objects
    ObjShip objShip;
    setShip(objShip);
    ObjAsteroid asteroids[ASTEROID_NUM * ASTEROID_DEAD_SPAWN * ASTEROID_DEAD_SPAWN];
    setAsteroids(asteroids, objShip);
    ObjBullet bullets[BULLET_NUM];
    setBullets(bullets);

    //set time
    clock_t t_start, t_end;
    double c_delta = 0;
    t_start = clock();
    t_end = clock();

    //set threads
    int rc;
    pthread_t t_draw;
    DrawThreadData draw_thread_my_data;
    setDrawThread(draw_thread_my_data, objShip, asteroids, bullets);
    pthread_create(& t_draw, NULL, drawThread, (void *)& draw_thread_my_data);

    //main loop
    while (objShip.lives > 0)
    {
        c_delta = difftime(t_end, t_start) / CLOCKS_PER_SEC;
        t_start = clock();
        //Update
        getEvent(objShip, bullets, c_delta);
        update(objShip, asteroids, bullets, c_delta);
        t_end = clock();
    }
    killDrawThread(draw_thread_my_data);
    delay(1000);
    settextjustify(CENTER_TEXT, CENTER_TEXT);
    outtextxy(getmaxx() / 2, getmaxy() /2, "You have lost!!!");
    swapbuffers();
    delay(5000);
    closegraph();
    fire->Release();
    largeExplosion->Release();
    mediumExplosion->Release();
    smallExplosion->Release();
    thrusterSound->Release();
    return 0;
}

////////////////////////////////////////FUNCTIONS////////////////////////////////////////
//////THREADS
void setDrawThread(DrawThreadData & draw_thread_my_data, ObjShip & objShip, ObjAsteroid *asteroids, ObjBullet *bullets)
{
    draw_thread_my_data.exit = false;
    draw_thread_my_data.objShip = & objShip;
    draw_thread_my_data.asteroids = asteroids;
    draw_thread_my_data.bullets = bullets;
}
void *drawThread(void *threadarg)
{
    DrawThreadData *my_data;
    my_data = (DrawThreadData *) threadarg;

    const double refresh_rate = 1.0 / REFRESH_RATE;
    clock_t t_start, t_end;
    double dt;
    while(1)
    {
        dt += difftime(t_end, t_start) / CLOCKS_PER_SEC;
        t_start = clock();
        if(dt >= refresh_rate)
        {
            setlinestyle(SOLID_LINE, 0, SHIP_THICKNESS);
            drawShip(* my_data->objShip);
            setlinestyle(SOLID_LINE, 0, 1);
            drawBullets(my_data->bullets);
            setlinestyle(SOLID_LINE, 0, ASTEROID_THICKNESS);
            drawAsteroids(my_data->asteroids,dt);
            swapbuffers();
            cleardevice();
            dt = 0;
        }
        if(my_data->exit)
            pthread_exit(NULL);
        t_end = clock();
    }
}
void killDrawThread(DrawThreadData & my_data)
{
    my_data.exit = true;
}
//////PHISIC
Point rand_point(){
    Point a;
    a.x = rand();
    a.y = rand();
    return a;
}
void point_rotate(Point origin, Point & point, float deg){
    float tempx, tempy, convRadDeg;
    convRadDeg = PI / 180;
    tempx = point.x - origin.x;
    tempy = point.y - origin.y;

    //point = transition + rotation
    point.x = (tempx * cos(deg * convRadDeg)) - (tempy * sin(deg * convRadDeg)) + origin.x;
    point.y = (tempx * sin(deg * convRadDeg)) + (tempy * cos(deg * convRadDeg)) + origin.y;
}
float distance_point_point(Point a, Point b){

    return pow((a.x -b.x) * (a.x -b.x) + (a.y -b.y) * (a.y -b.y), 1.0 / 2);
}
void drawTriangle(Point a, Point b, Point c){
    line(a.x, a.y, b.x, b.y);
    line(b.x, b.y, c.x, c.y);
    line(c.x, c.y, a.x, a.y);
}
Point point_add(Point a, Point b){
    a.x += b.x;
    a.y += b.y;
    return a;
}
Point point_sca_prod(Point a, float b){
    a.x *= b;
    a.y *= b;
    return a;
}
float module(Point origin, Point a){
    return pow(((a.x - origin.x) * (a.x - origin.x) + (a.y - origin.y) * (a.y - origin.y)), 1.0 / 2);
}
//////COLLISIONS
bool collision_circle_circle(Point a, int radius_a, Point b, int radius_b){
    if(distance_point_point(a, b) - (radius_a + radius_b) > 0)
        return false;
    return true;
}
bool collision_point_circle(Point origin, int radius, Point b){
    if(distance_point_point(origin, b) - radius > 0)
        return false;
    return true;
}
//////GENERAL
void play_explosion(Asteroid_type type)
{
    switch(type)
    {
        case BIG:
            largeExplosion->Play();
            break;
        case MEDIUM:
            mediumExplosion->Play();
            break;
        case SMALL:
            smallExplosion->Play();
            break;
    }
}
void getEvent(ObjShip & objShip, ObjBullet *bullets, double dt){
    static double time_to_wait;
    time_to_wait -= dt;
    if(GetKeyState(VK_UP) & 0x8000)
    {
        // up down
        objShip.thrusters_active = true;
        Point tempVeocity;
        tempVeocity = objShip.velocity;
        objShip.velocity = point_add(objShip.velocity, point_sca_prod(objShip.V, (SHIP_ACCELLERATION * dt)));
        if(module(POINT_NULL, objShip.velocity) > SHIP_MAX_SPEED)//dont fly too fast se vado troppo veloce
        {
            objShip.velocity = tempVeocity;
        }
    }
    if(GetKeyState(VK_LEFT) & 0x8000)
    {
        // left down
        point_rotate(POINT_NULL, objShip.V, -SHIP_TURN_SPEED * dt);
    }
    if(GetKeyState(VK_RIGHT) & 0x8000)
    {
    // right down
        point_rotate(POINT_NULL, objShip.V, SHIP_TURN_SPEED * dt);
    }
    if(GetKeyState(VK_SPACE) & 0x8000)
    {
        // shoot
        int i;
        if(time_to_wait <= 0)
        for(i = 0; i < BULLET_NUM; i++)
        {
            if(bullets[i].active == false)
           {
               bullets[i].active = true;
               bullets[i].origin = point_add(objShip.origin, point_sca_prod(objShip.V, SHIP_EXTERNAL_RADIUS + BULLET_SPAWN_DISTANCE));
               bullets[i].velocity = point_sca_prod(objShip.V, BULLET_SPEED);
               bullets[i].distance_left = BULLET_MAX_DISTANCE;
               time_to_wait = BULLET_DELAY;
               //fire->Play();
               break;
           }
        }
    }
}
void update(ObjShip & objShip, ObjAsteroid *asteroids, ObjBullet *bullets, double dt){
    int i,j;
    //update position ship
    objShip.origin = point_add(objShip.origin, point_sca_prod(objShip.velocity, dt));
    //update ship velocity
    if(module(POINT_NULL, objShip.velocity) > 0)
    {
        objShip.deceleration = point_sca_prod(objShip.velocity, 1 / module(POINT_NULL, objShip.velocity) * SHIP_DECELERATION * dt);
        point_rotate(POINT_NULL, objShip.deceleration, 180);
        objShip.velocity = point_add(objShip.velocity, objShip.deceleration);
    }

    //check oos
    check_oos(objShip.origin, SHIP_EXTERNAL_RADIUS);
    //update asteroids
    for(i = 0; i < ASTEROID_NUM * ASTEROID_DEAD_SPAWN * ASTEROID_DEAD_SPAWN; i++)
    {
        if(asteroids[i].active)
        {
            asteroids[i].origin = point_add(asteroids[i].origin, point_sca_prod(asteroids[i].velocity, dt));
            check_oos(asteroids[i].origin, asteroids[i].radius + asteroids[i].delta_edges);
        }
    }
    //update bullets
    for(i = 0; i < BULLET_NUM; i++)
    {
        if(bullets[i].active == true)
        {
            bullets[i].origin = point_add(bullets[i].origin, point_sca_prod(bullets[i].velocity, dt));
            bullets[i].distance_left -= module(POINT_NULL, point_sca_prod(bullets[i].velocity, dt));
            check_oos(bullets[i].origin, 0);
            if(bullets[i].distance_left <= 0)
                bullets[i].active = false;
        }
    }
    //check collisions
    //asteroid-bullet
    for(i = 0; i < BULLET_NUM; i++)
    {
        if(bullets[i].active == true)
        {
            for(j = 0; j < ASTEROID_NUM * ASTEROID_DEAD_SPAWN * ASTEROID_DEAD_SPAWN; j++)
            {
                if(asteroids[j].active)
                    if(collision_point_circle(asteroids[j].origin, asteroids[j].radius, bullets[i].origin) == true)
                    {
                        bullets[i].active = false;
                        asteroids[j].lives--;
                        if(asteroids[j].lives <= 0)
                        {
                            asteroids[j].active = false;
                            //play_explosion(asteroids[j].type);

                            if(asteroids[j].type != SMALL)
                            {
                                int k;
                                Point origin;
                                Asteroid_type type;
                                origin = asteroids[j].origin;
                                type = getNextType(asteroids[j].type);
                                for(k = 0; k < ASTEROID_DEAD_SPAWN; k++)
                                {
                                    spawnAsteroid(asteroids, type, origin);
                                }
                            }
                        }
                    }
            }
        }
    }
    //asteroid-ship
    for(i = 0; i < ASTEROID_NUM * ASTEROID_DEAD_SPAWN * ASTEROID_DEAD_SPAWN; i++)
    {
        if(asteroids[i].active)
        {
            if(collision_circle_circle(asteroids[i].origin, asteroids[i].radius, objShip.origin, SHIP_EXTERNAL_RADIUS))
            {
                objShip.lives--;
                asteroids[i].active = false;
                //play_explosion(asteroids[i].type);
            }
        }
    }
}
void drawPoligon(Point *points, int n){
    int i;
    for(i = 0; i < n; i++)
    {
        line(points[i].x, points[i].y, points[(i + 1) % n].x, points[(i + 1) % n].y);
    }
}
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
//////SHIP
void setShip(ObjShip & objShip){
    objShip.origin.x = getmaxx() / 2;
    objShip.origin.y = getmaxy() / 2;

    objShip.V.x = 0;
    objShip.V.y = -1;

    objShip.velocity.x = 0;
    objShip.velocity.y = 0;

    objShip.deceleration.x = 0;
    objShip.deceleration.y = 0;

    objShip.thrusters_active = false;

    objShip.lives = SHIP_LIVES;
}
void drawShip(ObjShip & objShip){
    int i;
    Point poligon[5];

    //set the points
    for(i = 0; i < 5; i++)
        poligon[i] = objShip.V;

    point_rotate(POINT_NULL, poligon[1], SHIP_EXTERNAL_TRIANGLE_FORM);
    point_rotate(POINT_NULL, poligon[4], -SHIP_EXTERNAL_TRIANGLE_FORM);

    point_rotate(POINT_NULL, poligon[2], SHIP_INTERNAL_TRIANGLE_FORM);
    point_rotate(POINT_NULL, poligon[3], -SHIP_INTERNAL_TRIANGLE_FORM);

    poligon[0] = point_add(objShip.origin, point_sca_prod(poligon[0], SHIP_EXTERNAL_RADIUS));
    poligon[1] = point_add(objShip.origin, point_sca_prod(poligon[1], SHIP_EXTERNAL_RADIUS));
    poligon[4] = point_add(objShip.origin, point_sca_prod(poligon[4], SHIP_EXTERNAL_RADIUS));
    poligon[2] = point_add(objShip.origin, point_sca_prod(poligon[2], SHIP_INTERNAL_RADIUS));
    poligon[3] = point_add(objShip.origin, point_sca_prod(poligon[3], SHIP_INTERNAL_RADIUS));

    drawPoligon(poligon, 5);

    //draw thrusters
    if(objShip.thrusters_active)
    {
        TStreamStatus status;
        thrusterSound->GetStatus(&status);
        Point thruster = objShip.V;
        point_rotate(POINT_NULL, thruster, 180);
        thruster = point_add(objShip.origin, point_sca_prod(thruster, SHIP_THRUSTERS_LENGHT));
        drawTriangle(poligon[2], poligon[3], thruster);
        if(status.fPlay == 0)
           // thrusterSound->Play();
        objShip.thrusters_active = false;
    }

}
//////ASTEROIDS
Asteroid_type getNextType(Asteroid_type type)
{
    if(type == BIG)
        return MEDIUM;
    if(type == MEDIUM)
        return SMALL;
}
void spawnAsteroid(ObjAsteroid * asteroids, Asteroid_type type, Point origin)
{
    int i;
    for(i = 0; i < ASTEROID_NUM * ASTEROID_DEAD_SPAWN * ASTEROID_DEAD_SPAWN; i++)
    {
        if(asteroids[i].active == false)
        {
            asteroids[i] = newAsteroid(type, origin);
            break;
        }

    }
}
ObjAsteroid newAsteroid(Asteroid_type type, Point origin)
{
    ObjAsteroid asteroid;
    //the origin is given
    asteroid.origin = origin;
    asteroid.V.x = 1;
    asteroid.V.y = 0;
    asteroid.active = true;
    point_rotate(POINT_NULL, asteroid.V, (rand() % 360));
    asteroid.type = type;
    //depending on the type
    int max_speed, max_rotation, num_vertex, delta_edges, lives, radius, i;

    switch(type)
    {
        case 0:
            max_speed = ASTEROID_BIG_MAX_SPEED;
            max_rotation = ASTEROID_BIG_MAX_ROTATION;
            num_vertex = ASTEROID_BIG_NUM_VERTEX;
            delta_edges = ASTEROID_BIG_DELTA_EDGES;
            lives = ASTEROID_BIG_LIVES;
            radius = ASTEROID_BIG_RADIUS;
            break;
        case 1:
            max_speed = ASTEROID_MEDIUM_MAX_SPEED;
            max_rotation = ASTEROID_MEDIUM_MAX_ROTATION;
            num_vertex = ASTEROID_MEDIUM_NUM_VERTEX;
            delta_edges = ASTEROID_MEDIUM_DELTA_EDGES;
            lives = ASTEROID_MEDIUM_LIVES;
            radius = ASTEROID_MEDIUM_RADIUS;
            break;
        case 2:
            max_speed = ASTEROID_SMALL_MAX_SPEED;
            max_rotation = ASTEROID_SMALL_MAX_ROTATION;
            num_vertex = ASTEROID_SMALL_NUM_VERTEX;
            delta_edges = ASTEROID_SMALL_DELTA_EDGES;
            lives = ASTEROID_SMALL_LIVES;
            radius = ASTEROID_SMALL_RADIUS;
            break;
    }
    asteroid.n_edges = num_vertex;
    asteroid.delta_edges = delta_edges;
    asteroid.radius = radius;
    asteroid.velocity.x = (rand() % (2*max_speed)) - max_speed;
    asteroid.velocity.y = (rand() % (2*max_speed)) - max_speed;
    asteroid.rotation = (rand() % (2*max_rotation)) - max_rotation;
    //set delta edges
    for(i = 0; i < num_vertex; i++)
    {
        asteroid.edges[i] = (rand() % (2 * delta_edges)) - delta_edges;
    }
    //set lives
    asteroid.lives = lives;
    return asteroid;

}

void drawAsteroids(ObjAsteroid *asteroids, double dt){
    int i, j;
    Point edges[ASTEROID_BIG_NUM_VERTEX];
    // for each asteroid
    for(i = 0; i < ASTEROID_NUM * ASTEROID_DEAD_SPAWN * ASTEROID_DEAD_SPAWN; i++)
    {
        if(asteroids[i].active)
        {
            //rotate asteroid
            point_rotate(POINT_NULL,asteroids[i].V, dt * asteroids[i].rotation);
            //set eges positions
            for(j = 0; j < asteroids[i].n_edges; j++)
            {
                edges[j] = asteroids[i].V;
                point_rotate(POINT_NULL, edges[j], j * (360 / asteroids[i].n_edges ));
                edges[j] = point_add(asteroids[i].origin, point_sca_prod(edges[j], (asteroids[i].radius - asteroids[i].edges[j])));
            }
            //draw
            drawPoligon(edges, asteroids[i].n_edges);
        }
    }
}
void setAsteroids(ObjAsteroid *asteroids, ObjShip objShip){
    int i;
    Point origin;
    int spawnDistance = ASTEROID_SPAWN_DISTANCE + SHIP_EXTERNAL_RADIUS + ASTEROID_BIG_RADIUS;
    for(i = 0; i < ASTEROID_NUM; i++)
    {
        do
        {
            origin.x = rand() % getmaxx();
            origin.y = rand() % getmaxy();
        }while(distance_point_point(origin, objShip.origin) < spawnDistance);
        asteroids[i] = newAsteroid(BIG, origin);
    }
    for(i = ASTEROID_NUM; i < ASTEROID_NUM * ASTEROID_DEAD_SPAWN * ASTEROID_DEAD_SPAWN; i++)
    {
        asteroids[i].active = false;
    }

}
//////BULLETS
void setBullets(ObjBullet *bullets){
    int i;
    for(i = 0; i < BULLET_NUM; i++)
    {
        bullets[i].active = false;
        bullets[i].origin = POINT_NULL;
        bullets[i].velocity = POINT_NULL;
        bullets[i].distance_left = BULLET_MAX_DISTANCE;
    }
}
void drawBullets(ObjBullet * bullets){
    int i;
    for(i = 0; i < BULLET_NUM; i++)
    {
        if(bullets[i].active == true)
            fillellipse(bullets[i].origin.x, bullets[i].origin.y, BULLET_THICKNESS, BULLET_THICKNESS);
    }
}


