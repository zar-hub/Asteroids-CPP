#ifndef ASTEROIDS_H_INCLUDED
#define ASTEROIDS_H_INCLUDED

//////////////////////////////////////DEFINITIONS////////////////////////////////////////////
#define PI 3.14159265
#define REFRESH_RATE 100
#define SCREEN_X 1024
#define SCREEN_Y 768
//////SOUNDS

//////SHIP
#define SHIP_TURN_SPEED 360
#define SHIP_ACCELLERATION 400
#define SHIP_MAX_SPEED 350
#define SHIP_EXTERNAL_RADIUS 15
#define SHIP_INTERNAL_RADIUS 10
#define SHIP_EXTERNAL_TRIANGLE_FORM 140
#define SHIP_INTERNAL_TRIANGLE_FORM 150
#define SHIP_LIVES 3
#define SHIP_THICKNESS 1
#define SHIP_DECELERATION 100
#define SHIP_THRUSTERS_LENGHT 20
#define SHIP_IMMORTAL_TICK 100
#define SHIP_IMMORTAL_TIME 3
#define SHIP_SHIELD_RADIUS 25
#define NEXT_LIFE_POINTS 10000

//////ASTEROID
enum Asteroid_type {BIG, MEDIUM, SMALL};
#define ASTEROID_DEAD_SPAWN 3
#define ASTEROID_NUM 7
#define ASTEROID_SPAWN_DISTANCE 100
#define ASTEROID_THICKNESS 1

#define ASTEROID_BIG_RADIUS 50
#define ASTEROID_BIG_MAX_SPEED 45
#define ASTEROID_BIG_MAX_ROTATION 20
#define ASTEROID_BIG_NUM_VERTEX 12
#define ASTEROID_BIG_DELTA_EDGES 12
#define ASTEROID_BIG_LIVES 1

#define ASTEROID_MEDIUM_RADIUS 30
#define ASTEROID_MEDIUM_MAX_SPEED 80
#define ASTEROID_MEDIUM_MAX_ROTATION 50
#define ASTEROID_MEDIUM_NUM_VERTEX 10
#define ASTEROID_MEDIUM_DELTA_EDGES 8
#define ASTEROID_MEDIUM_LIVES 1

#define ASTEROID_SMALL_RADIUS 15
#define ASTEROID_SMALL_MAX_SPEED 250
#define ASTEROID_SMALL_MAX_ROTATION 100
#define ASTEROID_SMALL_NUM_VERTEX 9
#define ASTEROID_SMALL_DELTA_EDGES 7
#define ASTEROID_SMALL_LIVES 1

//BULLET
#define BULLET_SPEED 600//it must be > of MAXSPEED
#define BULLET_NUM 5
#define BULLET_SPAWN_DISTANCE 0
#define BULLET_MAX_DISTANCE 600
#define BULLET_THICKNESS 2
#define BULLET_DELAY 0.30

//HUD
#define HUD_CORNER_DISTANCE 20
#define HUD_SHIP_LIVES_DISTANCE -5
#define HUD_SCORE_X 700
#define HUD_SCORE_SPACE 20
#define HUD_SCORE_SCALE 7
#define SCORE_INCREASE 100

//FONT
#define LETTERS 36
#define POINTS_PER_LETTER 15

//SCREEN PRINTER
#define SCREEN_PRINTER_SCALE 32
#define SCREEN_SCORE_SPACE 70

//KEYS
#define KEY_SHOOT VK_SPACE
#define KEY_SPEED_UP VK_UP
#define KEY_TURN_LEFT VK_LEFT
#define KEY_TURN_RIGHT VK_RIGHT

//PARTICLES
#define PARTICLES_NUM 18
#define PARTICLES_MAX_RADIUS 2
#define PARTICLES_MAX_VELOCITY 600
#define PARTICLES_LIFE_TIME 1.2
#define PARTICLES_MAX_ACTIVE 13

//CAMERA
#define SHAKE_X_W 40
#define SHAKE_X_R 10
#define SHAKE_Y_W 30
#define SHAKE_Y_R 5

//INITIAL LOGO
#define LOGO_PARTICLES 200
#define DOT_RADIUS 20
#define DOT_DISTANCE 80
#define DOT_X 420
#define DOT_Y 500
#define WORD_DISTANCE 50
/////////////////////////////////////////////PARTICLES//////////////////////////////////////////
typedef struct _Point{
    float x;
    float y;
}Point;

typedef struct _SelectionDot{
    int radius;
    bool selected;
    Point origin;
}SelectionDot;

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
public:
    bool active;
    void spawnParticles(int, int);
    void updateParticles(double);
    void drawParticles();
};
void setParticles(ClassParticles *Particles);

///////////////////////////////////////////STRUCTS///////////////////////////////////////////

typedef struct _ObjShip{
    //V[0] is the vertex
    Point V;
    Point origin;
    Point velocity;
    Point deceleration;
    bool thrusters_active;
    int lives;
    bool immortal;
    bool shield_up;
    bool can_shoot;
}ObjShip;
typedef struct _ObjAsteroid{
    Point origin;
    Point velocity;
    Point V;
    Asteroid_type type;
    float rotation;
    int n_edges;
    int delta_edges;
    int edges[ASTEROID_BIG_DELTA_EDGES];
    int lives;
    int radius;
    bool active;
}ObjAsteroid;
typedef struct _ObjBullet{
    Point origin;
    Point velocity;
    bool active;
    float distance_left;
}ObjBullet;

typedef struct _SoundThreadData
{
    bool exit;
    bool play_thruster;
    bool play_small_explosion;
    bool play_medium_explosion;
    bool play_big_explosion;
    bool play_fire;
    bool play_ship_explosion;
    bool play_shield_up;
    bool play_shield_down;
}SoundThreadData;
typedef struct _DrawThreadData
{
    bool exit;
    bool do_stuff;
    ObjShip *objShip;
    ObjAsteroid *asteroids;
    ObjBullet *bullets;
    ClassParticles *Particles;
    double *dt;
}DrawThreadData;
/////////////////////////////////////////////FUNCTIONS////////////////////////////////////////
//////BIG FUNCTIONS
int game();
int logo();
int score();

//////THREADS
void setSoundThread(SoundThreadData & sound_thread_my_data);
void *soundThread(void *threadarg);
void killSoundThread(SoundThreadData & my_data);
void setDrawThread(DrawThreadData & draw_thread_my_data, ObjShip & objShip, ObjAsteroid *asteroids, ObjBullet *bullets, double & dt, ClassParticles *Particles);
void *drawThread(void *threadarg);
void Draw(DrawThreadData & my_data);
void killDrawThread(DrawThreadData & my_data);
//////PHISIC
void point_rotate(Point origin, Point & point, float deg);
float module(Point origin, Point a);
Point point_sca_prod(Point a, float b);
Point point_add(Point a, Point b);
Point rand_point();
float distance_point_point(Point a, Point b);
/////COLLISIONS
bool collision_circle_circle(Point a, int radius_a, Point b, int radius_b);
bool collision_point_circle(Point origin, int radius, Point b);
//////GENERAL
void getEvent(ObjShip & objShip, ObjBullet *bullets, double dt, SoundThreadData & threadData);
void update(ObjShip & objShip, ObjAsteroid *asteriods, ObjBullet *bullets, double dt, SoundThreadData & threadData, ClassParticles *Particles);
void drawTriangle(Point a, Point b, Point c);
void drawPoligon(Point *points, int n);
void check_oos(Point & origin, int radius);
void play_explosion(Asteroid_type type, SoundThreadData & threadData);
//////SHIP
void setShip(ObjShip & objShip);
void drawShip(ObjShip & objShip);
//////ASTEROID
Asteroid_type getNextType(Asteroid_type type);
void setAsteroids(ObjAsteroid *asteroids, ObjShip objShip);
void drawAsteroids(ObjAsteroid *asteroids, double dt);
ObjAsteroid newAsteroid(Asteroid_type type, Point origin);
void spawnAsteroid(ObjAsteroid * asteroids, Asteroid_type type, Point origin);
//////BULLETS
void setBullets(ObjBullet *bullets);
void drawBullets(ObjBullet * bullets);
//////HUD
void setHudShip(ObjShip & hud);
void hudDrawLives(int lives);
void hudDrawScore();
void drawScore(Point origin, int scale, int space);
void screenPrinter(char *namefile);
//FONT
void setFont(Point font[][POINTS_PER_LETTER]);
void drawletter(char ch, Point coord, int scale);
void drawWord(char *word, Point coord, int scale, int distance);
//////CAMERA
bool updateCameraShake(double dt, float dx, float dy, bool reset);
//////LOGO
void updateLogo(float dt);
void logoPrinter(char *namefile);
void drawDot(SelectionDot dot);
//////FINAL TOUCHES
void updateScore();

#endif // ASTEROIDS_H_INCLUDED
