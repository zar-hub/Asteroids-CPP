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

Point font[LETTERS][POINTS_PER_LETTER];
Point POINT_NULL;
Point CAMERA_SHAKE;
Point LOGO_MOVE;
int SCORE;

int main()
{
    //initializes random numbers
    time_t t;
    srand((unsigned) time(&t));

    //initialize screen
    initwindow(SCREEN_X, SCREEN_Y, "Asteroids.exe", 0, 0, true, true);
    setactivepage(0);
    setvisualpage(1);

    //set font
    setFont(font);

    int CONDITION = 3;

    while(CONDITION != 2)
    {

        switch(CONDITION)
        {
        case 3:
            CONDITION = logo();
            break;
        case 0:
            CONDITION = game();
            break;
        case 1:
            CONDITION = score();
            break;
        }
    }
    closegraph();
    return 0;
}

////////////////////////////////////////FUNCTIONS////////////////////////////////////////
//////BIG FUNCTIONS
int score()
{
    int i, j;
    char names[12][20], ch;

    for(i = 0; i < 12; i++)
        for(j = 0; j < 20; j++)
            names[i][j] = '\0';

    FILE* pf;
    pf = fopen("scores.txt","r");
    i = 0;
    j = 0;
    while(!feof(pf))
    {
        ch = ' ';
        fscanf(pf, "%c", &ch);
        names[i][j++] = ch;
        if(ch == '\n')
        {
            names[i][--j] = '\0';
            j = 0;
            i++;
        }
    }
    names[i][--j] = '\0';

    setlinestyle(0,0,2);
    cleardevice();
    i = 0;
    while(names[i][0] != '\0')
    {
        screenPrinter("scores_layout.txt");
        drawWord(names[i++], {100,60 + i * 65}, 13, 50);
    }
    swapbuffers();
    cleardevice();
    Sleep(6000);

    fclose(pf);
    return 3;
}

int logo()
{
    //random stuff
    int i ,selected = 0;
    bool acceptInput = false;
    bool exit = false;

    LOGO_MOVE.x = 0;
    LOGO_MOVE.y = 0;

    float convRadDeg = PI / 180;

    //time
    static float d_t = 0;
    float dt = 0;

    Point distance;
    distance.x = WORD_DISTANCE;
    distance.y = -DOT_RADIUS;

    //set dots
    SelectionDot dot[3];
    dot[0].selected = true;
    dot[1].selected = false;
    dot[2].selected = false;

    dot[0].radius = DOT_RADIUS;
    dot[1].radius = DOT_RADIUS;
    dot[2].radius = DOT_RADIUS;

    for(i = 0; i < 3; i++)
        dot[i].origin.x = DOT_X;

    dot[0].origin.y = DOT_Y;
    for(i = 1; i < 3; i++)
    {
          dot[i].origin.y = dot[0].origin.y + (i * DOT_DISTANCE);
    }

    //set particles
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
        else
        {
            logoParticles[i].radius.x = 1;
            logoParticles[i].radius.y = 1;
        }
    }
    //main loop
    while(!exit)
    {
        setlinestyle(0, 0, 4);
        logoPrinter("logo.txt");
        setfillstyle(SOLID_FILL, WHITE);
        setlinestyle(0, 0, 1);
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
        //draw dots
        for(i = 0; i < 3; i++)
            drawDot(dot[i]);
        //draw words
        setlinestyle(SOLID_LINE, 0, 2);
        drawWord("play", point_add(dot[0].origin, distance), 10, 30);
        drawWord("scores", point_add(dot[1].origin, distance), 10, 30);
        drawWord("exit", point_add(dot[2].origin, distance), 10, 30);

        //update
        if(GetKeyState(VK_UP) & 0x8000 && acceptInput)
        {
            dot[selected].selected = false;
            selected--;
            if( selected == -1)
                selected = 2;
            dot[selected].selected = true;
            acceptInput = false;
            d_t = 0;
        }
        if(GetKeyState(VK_DOWN) & 0x8000 && acceptInput)
        {
            dot[selected].selected = false;
            selected++;
            if( selected == 3)
                selected = 0;
            dot[selected].selected = true;
            acceptInput = false;
            d_t = 0;
        }
        if(GetKeyState(VK_RETURN) & 0x8000 && acceptInput)
        {
           d_t = 0;
           return selected;
        }
        if(acceptInput == false)
        {
            d_t += 0.02;
            if(d_t > 0.2)
                acceptInput = true;
        }

        swapbuffers();
        cleardevice();
        Sleep(20);
    }
}

int game()
{
    //set point null
    POINT_NULL.x = 0;
    POINT_NULL.y = 0;

    //set camera shake
    CAMERA_SHAKE.x = 0;
    CAMERA_SHAKE.y = 0;

    //set major objects
    ObjShip objShip;
    setShip(objShip);
    ObjAsteroid asteroids[ASTEROID_NUM * ASTEROID_DEAD_SPAWN * ASTEROID_DEAD_SPAWN];
    setAsteroids(asteroids, objShip);
    ObjBullet bullets[BULLET_NUM];
    setBullets(bullets);
    SCORE = 0;

    //set time
    const double refresh_rate = 1.0 / REFRESH_RATE;
    clock_t t_start, t_end;
    double d_delta = 0, c_delta = 0;
    t_start = clock();
    t_end = clock();

    //set particles
    ClassParticles Particles[PARTICLES_MAX_ACTIVE];
    setParticles(Particles);

    //set threads
    pthread_t t_draw, t_sound;
    DrawThreadData draw_thread_my_data;
    setDrawThread(draw_thread_my_data, objShip, asteroids, bullets, d_delta, Particles);
    pthread_create(& t_draw, NULL, drawThread, (void *)& draw_thread_my_data);
    SoundThreadData sound_thread_my_data;
    setSoundThread(sound_thread_my_data);
    pthread_create(& t_sound, NULL, soundThread, (void *)& sound_thread_my_data);
    //reset graphic
    setactivepage(0);
    setvisualpage(1);
    cleardevice();

    //main game loop
    while (objShip.lives > 0)
    {
        d_delta += difftime(t_end, t_start) / CLOCKS_PER_SEC;
        c_delta = difftime(t_end, t_start) / CLOCKS_PER_SEC;
        t_start = clock();
        //Update
        getEvent(objShip, bullets, c_delta, sound_thread_my_data);
        update(objShip, asteroids, bullets, c_delta, sound_thread_my_data, Particles);
        //Draw
        if(d_delta >= refresh_rate)
        {
            Draw(draw_thread_my_data);
            d_delta = 0;
        }
        t_end = clock();
    }
    killDrawThread(draw_thread_my_data);
    delay(1000);
    screenPrinter("lost.txt");
    drawScore({100, 630}, 27, SCREEN_SCORE_SPACE);
    killSoundThread(sound_thread_my_data);
    swapbuffers();
    updateScore();
    return 3;
}

//////THREADS
void setSoundThread(SoundThreadData & sound_thread_my_data)
{
    sound_thread_my_data.exit = false;
    sound_thread_my_data.play_big_explosion = false;
    sound_thread_my_data.play_fire = false;
    sound_thread_my_data.play_medium_explosion = false;
    sound_thread_my_data.play_small_explosion = false;
    sound_thread_my_data.play_thruster = false;
    sound_thread_my_data.play_ship_explosion = false;
    sound_thread_my_data.play_shield_up = false;
    sound_thread_my_data.play_shield_down = false;
}
void *soundThread(void *threadarg)
{
    SoundThreadData *my_data;
    my_data = (SoundThreadData *) threadarg;
    using namespace libZPlay;
    ZPlay *fire = CreateZPlay();
    ZPlay *largeExplosion = CreateZPlay();
    ZPlay *mediumExplosion = CreateZPlay();
    ZPlay *smallExplosion = CreateZPlay();
    ZPlay *thrusterSound = CreateZPlay();
    ZPlay *shipExplosion = CreateZPlay();
    ZPlay *shieldUp = CreateZPlay();
    ZPlay *shieldDown = CreateZPlay();
    //initialize sounds
    fire->OpenFile("bin\\sound\\fire.wav", sfAutodetect);
    largeExplosion->OpenFile("bin\\sound\\bangLarge.wav", sfAutodetect);
    mediumExplosion->OpenFile("bin\\sound\\bangMedium.wav", sfAutodetect);
    smallExplosion->OpenFile("bin\\sound\\bangSmall.wav", sfAutodetect);
    thrusterSound->OpenFile("bin\\sound\\thrust.wav", sfAutodetect);
    shipExplosion->OpenFile("bin\\sound\\shipExplosion.wav", sfAutodetect);
    shieldUp->OpenFile("bin\\sound\\shieldUp.wav", sfAutodetect);
    shieldDown->OpenFile("bin\\sound\\shieldDown.wav", sfAutodetect);
    while(! my_data->exit)
    {
        if(my_data->play_fire)
        {
            fire->Stop();
            fire->Play();
            my_data->play_fire = false;
        }
        if(my_data->play_big_explosion)
        {
            largeExplosion->Stop();
            largeExplosion->Play();
            my_data->play_big_explosion = false;
        }
        if(my_data->play_medium_explosion)
        {
            mediumExplosion->Stop();
            mediumExplosion->Play();
            my_data->play_medium_explosion = false;
        }
        if(my_data->play_small_explosion)
        {
            smallExplosion->Stop();
            smallExplosion->Play();
            my_data->play_small_explosion = false;
        }
        if(my_data->play_thruster)
        {
            thrusterSound->Play();
            my_data->play_thruster = false;
        }
        if(my_data->play_ship_explosion)
        {
            shipExplosion->Play();
            my_data->play_ship_explosion = false;
        }
        if(my_data->play_shield_up)
        {
            shieldUp->Play();
            my_data->play_shield_up = false;
        }
        if(my_data->play_shield_down)
        {
            shieldDown->Play();
            my_data->play_shield_down = false;
        }
    }
    //delelte
    fire->Release();
    largeExplosion->Release();
    mediumExplosion->Release();
    smallExplosion->Release();
    thrusterSound->Release();
    shipExplosion->Release();
    shieldUp->Release();
    shieldDown->Release();
    pthread_exit(NULL);
}
void killSoundThread(SoundThreadData & my_data)
{
    my_data.exit = true;
}
void setDrawThread(DrawThreadData & draw_thread_my_data, ObjShip & objShip, ObjAsteroid *asteroids, ObjBullet *bullets, double & dt, ClassParticles *Particles)
{
    draw_thread_my_data.do_stuff = false;
    draw_thread_my_data.exit = false;
    draw_thread_my_data.objShip = & objShip;
    draw_thread_my_data.asteroids = asteroids;
    draw_thread_my_data.bullets = bullets;
    draw_thread_my_data.dt = & dt;
    draw_thread_my_data.Particles = Particles;
}
void *drawThread(void *threadarg)
{
    int i;
    DrawThreadData *my_data;
    my_data = (DrawThreadData *) threadarg;
    while(!my_data->exit)
    {
        if(my_data->do_stuff)
        {
            setlinestyle(SOLID_LINE, 0, SHIP_THICKNESS);
            drawShip(* my_data->objShip);
            setlinestyle(SOLID_LINE, 0, 1);
            setfillstyle(SOLID_FILL, WHITE);
            drawBullets(my_data->bullets);
            setlinestyle(SOLID_LINE, 0, ASTEROID_THICKNESS);
            drawAsteroids(my_data->asteroids, * my_data->dt);
            for(i = 0; i < PARTICLES_MAX_ACTIVE; i++)
            {
                if(my_data->Particles[i].active)
                    my_data->Particles[i].drawParticles();
            }

            hudDrawLives(my_data->objShip->lives);
            hudDrawScore();
            swapbuffers();
            cleardevice();
            my_data->do_stuff = false;
        }
    }
    pthread_exit(NULL);
}
void Draw(DrawThreadData & my_data)
{
    my_data.do_stuff = true;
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
void play_explosion(Asteroid_type type, SoundThreadData & threadData)
{
    switch(type)
    {
        case BIG:
            threadData.play_big_explosion = true;
            break;
        case MEDIUM:
            threadData.play_medium_explosion = true;
            break;
        case SMALL:
            threadData.play_small_explosion = true;
            break;
    }
}
void getEvent(ObjShip & objShip, ObjBullet *bullets, double dt, SoundThreadData & threadData){
    static double time_to_wait;
    time_to_wait -= dt;
    if(GetKeyState(KEY_SPEED_UP) & 0x8000)
    {
        // up down
        threadData.play_thruster = true;
        objShip.thrusters_active = true;
        Point tempVeocity;
        tempVeocity = objShip.velocity;
        objShip.velocity = point_add(objShip.velocity, point_sca_prod(objShip.V, (SHIP_ACCELLERATION * dt)));
        if(module(POINT_NULL, objShip.velocity) > SHIP_MAX_SPEED)//dont fly too fast se vado troppo veloce
        {
            objShip.velocity = tempVeocity;
        }
    }
    if(GetKeyState(KEY_TURN_LEFT) & 0x8000)
    {
        // left down
        point_rotate(POINT_NULL, objShip.V, -SHIP_TURN_SPEED * dt);
    }
    if(GetKeyState(KEY_TURN_RIGHT) & 0x8000)
    {
    // right down
        point_rotate(POINT_NULL, objShip.V, SHIP_TURN_SPEED * dt);
    }
    if(GetKeyState(KEY_SHOOT) & 0x8000 && objShip.can_shoot)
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
               threadData.play_fire = true;
               break;
           }
        }
    }
}
void update(ObjShip & objShip, ObjAsteroid *asteroids, ObjBullet *bullets, double dt, SoundThreadData & threadData, ClassParticles *Particles){
    int i,j,k;
    static double immortal_time_left;
    static int next_life_points = 0;
    static bool uShake = false;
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
                        //particles;
                        k = 0;
                        while(Particles[k].active)
                            k++;
                        Particles[k].spawnParticles(bullets[i].origin.x, bullets[i].origin.y);
                        bullets[i].active = false;
                        asteroids[j].lives--;
                        if(asteroids[j].lives <= 0)
                        {
                            asteroids[j].active = false;
                            play_explosion(asteroids[j].type, threadData);
                            SCORE += SCORE_INCREASE;
                            next_life_points += SCORE_INCREASE;
                            if(next_life_points == NEXT_LIFE_POINTS)
                            {
                                objShip.lives++;
                                next_life_points = 0;
                            }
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
    if(objShip.immortal == false)
    {
       for(i = 0; i < ASTEROID_NUM * ASTEROID_DEAD_SPAWN * ASTEROID_DEAD_SPAWN; i++)
        {
            if(asteroids[i].active)
            {
                if(collision_circle_circle(asteroids[i].origin, asteroids[i].radius, objShip.origin, SHIP_EXTERNAL_RADIUS))
                {
                    objShip.lives--;
                    uShake = true;
                    updateCameraShake(dt, 8, 10, true);
                    objShip.immortal = true;
                    objShip.shield_up = true;
                    objShip.can_shoot = false;
                    threadData.play_ship_explosion = true;
                    threadData.play_shield_up = true;
                    immortal_time_left = SHIP_IMMORTAL_TIME;
                    asteroids[i].active = false;
                    play_explosion(asteroids[i].type, threadData);
                }
            }
        }
    }
    //update ship vulnerability
    if(objShip.immortal)
    {
        if((immortal_time_left -= dt) <= 0)
        {
            objShip.immortal = false;
            objShip.shield_up = false;
            objShip.can_shoot = true;
            threadData.play_shield_down = true;
        }
    }
    //update particles
    for(i = 0; i < PARTICLES_MAX_ACTIVE; i++)
    {
        if(Particles[i].active)
        {
            Particles[i].updateParticles(dt);
        }
    }
    //camera
    if(uShake)
        uShake = updateCameraShake(dt, 0, 0, false);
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

    objShip.immortal = false;

    objShip.shield_up = false;
    objShip.can_shoot = true;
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

    for(i = 0; i < 5; i++)
    {
       poligon[i] = point_add(poligon[i], CAMERA_SHAKE);
    }

    drawPoligon(poligon, 5);

    //draw thrusters
    if(objShip.thrusters_active)
    {
        //TStreamStatus status;
        //thrusterSound->GetStatus(&status);
        Point thruster = objShip.V;
        point_rotate(POINT_NULL, thruster, 180);
        thruster = point_add(point_add(objShip.origin , point_sca_prod(thruster, SHIP_THRUSTERS_LENGHT)), CAMERA_SHAKE);
        drawTriangle(poligon[2], poligon[3], thruster);
        objShip.thrusters_active = false;
    }

    //draw shield
    if(objShip.shield_up)
    {
        circle(objShip.origin.x + CAMERA_SHAKE.x, objShip.origin.y + CAMERA_SHAKE.y, SHIP_SHIELD_RADIUS);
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
            point_rotate(POINT_NULL, asteroids[i].V, dt * asteroids[i].rotation);

            //set eges positions
            for(j = 0; j < asteroids[i].n_edges; j++)
            {
                edges[j] = asteroids[i].V;
                point_rotate(POINT_NULL, edges[j], j * (360 / asteroids[i].n_edges ));
                edges[j] = point_add(asteroids[i].origin, point_sca_prod(edges[j], (asteroids[i].radius - asteroids[i].edges[j])));
                edges[j].x += CAMERA_SHAKE.x;
                edges[j].y += CAMERA_SHAKE.y;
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
            fillellipse(bullets[i].origin.x + CAMERA_SHAKE.x, bullets[i].origin.y + CAMERA_SHAKE.y, BULLET_THICKNESS, BULLET_THICKNESS);
    }
}

//////HUD
void setHudShip(ObjShip & hud)
{
    //ship is up
    hud.V.x = 0;
    hud.V.y = -1;

    hud.origin.x = HUD_CORNER_DISTANCE + SHIP_EXTERNAL_RADIUS - CAMERA_SHAKE.x;

    hud.origin.y = HUD_CORNER_DISTANCE + SHIP_EXTERNAL_RADIUS - CAMERA_SHAKE.y;

    hud.thrusters_active = false;
    hud.shield_up = false;
}

void hudDrawLives(int lives)
{
    int i;
    ObjShip hudShip;
    setHudShip(hudShip);
    for(i = 0; i < lives; i++)
    {
        drawShip(hudShip);
        hudShip.origin.x += HUD_SHIP_LIVES_DISTANCE + (2 * SHIP_EXTERNAL_RADIUS);
    }

}

void hudDrawScore()
{
    Point origin;
    origin.x = HUD_SCORE_X;
    origin.y = HUD_CORNER_DISTANCE;
    drawWord("score", origin, HUD_SCORE_SCALE, HUD_SCORE_SPACE);
    origin.x += 6 * HUD_SCORE_SPACE; //change the muner for the space
    drawScore(origin, HUD_SCORE_SCALE, HUD_SCORE_SPACE);

}

void setFont(Point font[][POINTS_PER_LETTER])
{
    int i, j, num, x;
    char ch;
    for(i = 0; i < LETTERS; i++)
        for(j = 0; j < POINTS_PER_LETTER; j++)
        {
            font[i][j].x = -1;
            font[i][j].y = -1;
        }
    FILE *pf;

    pf = fopen("font.txt", "r");
    for(i = 0; i < LETTERS; i++)
    {
        while(ch != ']')
        {
             fscanf(pf, "%c", &ch);
        }
        ch='\0';
        fscanf(pf, "%d", &num);
        for(j = 0; j < (num / 2); j++)
        {
            fscanf(pf, "%d", &x);
            font[i][j].x = x;
            fscanf(pf, "%d", &x);
            font[i][j].y = x;
        }
    }
    fclose(pf);
}

//////FONT
void drawletter(char ch, Point coord, int scale)
{
    int letter, i;
    if(ch >= '0' && ch <= '9')
    {
        letter = 26 + (int)ch - '0';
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

void drawWord(char *word, Point coord, int scale, int distance)
{
    char ch;
    int i = 0;
    while(word[i] != '\0')
    {
        if(word[i] == ' ')
        {
             coord.x += distance;
             i++;
        }
        drawletter(word[i++], coord, scale);
        coord.x += distance;
    }
}

void drawScore(Point origin, int scale, int space)
{
    int num, temp, i = 0;

    num = SCORE;
    temp = num;

    num = 0;
    if(temp != 0)
    {
        while(temp > 0)
        {
            num += temp - temp / 10 * 10;
            temp /= 10;
            num *= 10;
            i++;
        }
        num /= 10;

        for(i; i > 0; i--)
        {
            drawletter(48 + num - num / 10 * 10, origin, scale);
            origin.x += space;
            num /= 10;
        }
    }
    else
        drawletter(48, origin, scale);
}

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
            line(a.x * SCREEN_PRINTER_SCALE, a.y * SCREEN_PRINTER_SCALE, b.x * SCREEN_PRINTER_SCALE, b.y * SCREEN_PRINTER_SCALE);
    }
    setfillstyle(CLOSE_DOT_FILL, RED);
     while(!feof(pf))
    {
            fscanf(pf, "%f", &a.x);
            fscanf(pf, "%f ", &a.y);
            floodfill(a.x * SCREEN_PRINTER_SCALE + 1, a.y * SCREEN_PRINTER_SCALE + 1, WHITE);
    }
    fclose(pf);
}
////////////////////////////////////////CLASSES////////////////////////////////
void ClassParticles::spawnParticles(int x, int y)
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

void setParticles(ClassParticles *Particles)
{
    int i;
    for(i = 0; i < PARTICLES_MAX_ACTIVE; i++)
    {
        Particles[i].active = false;
    }
}

//////CAMERA
bool updateCameraShake(double dt, float dx, float dy, bool reset)
{
    static double time = 0;
    static Point radius, decrease;
    if(reset)
    {
        time = 0;
        radius.x = SHAKE_X_R;
        radius.y = SHAKE_Y_R;
        decrease.x = dx;
        decrease.y = dy;
    }
    time += dt;
    CAMERA_SHAKE.x = radius.x * cos(time * SHAKE_X_W);
    CAMERA_SHAKE.y = radius.y * cos(time * SHAKE_Y_W);
    if((radius.x -= dt * decrease.x) <= 0)
        radius.x = 0;
     if((radius.y -= dt * decrease.y) <= 0)
    radius.y = 0;
    if(radius.x == 0 && radius.y == 0)
        return false;
    else return true;
}

//////LOGO
void updateLogo(float dt)
{
    static int r = 20;
    static float w  = PI;
    LOGO_MOVE.y = r * cos(w * dt);
}
void logoPrinter(char *namefile)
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

void drawDot(SelectionDot dot)
{
    //sqare
    Point sq[4];
    sq[0] = dot.origin;
    sq[0].x += dot.radius;
    int i;
    for(i = 1; i < 4; i++)
    {
        sq[i] =  sq[0];
        point_rotate(dot.origin, sq[i], 90 * i);
    }

    drawPoligon(sq, 4);
    if(dot.selected == true)
        setfillstyle(SOLID_FILL, WHITE);

    else
        setfillstyle(SOLID_FILL, BLACK);

    floodfill(dot.origin.x, dot.origin.y, WHITE);
}

void updateScore()
{
    int i, j;
    char ch, newName[4];
    for(i = 0; i < 4; i++)
        newName[i] = '\0';
    cleardevice();
    drawWord("insert three letters", {50,50}, 12, 35);
    swapbuffers();
    cleardevice();
    i = 0;
    fflush(stdin);
    //get name
    while(i < 3)
    {
        if(kbhit())
        {
            ch = getch();
            if(ch >= 'a' && ch <= 'z')
                {
                     newName[i++] = ch;
                     drawWord("insert three letters", {50,50}, 14, 35);
                     drawWord(newName, {50, 150}, 13, 40);
                     swapbuffers();
                     cleardevice();
                }
        }
    }

    FILE* pf;
    pf = fopen("scores.txt","a");
    fprintf(pf,"\n");
    for(i = 0; i < 3; i++)
        fprintf(pf,"%c", newName[i]);
    fprintf(pf," ");
    //now i add the num
    int num, temp;

    num = SCORE;
    temp = num;

    num = 0;
    if(temp != 0)
    {
        while(temp > 0)
        {
            num += temp - temp / 10 * 10;
            temp /= 10;
            num *= 10;
            i++;
        }
        num /= 10;

        for(i; i > 0; i--)
        {
            fprintf(pf,"%c", (48 + num - num / 10 * 10));;
            num /= 10;
        }
    }
    else
        fprintf(pf,"%c", 48);
    fclose(pf);
}
