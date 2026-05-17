#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#include <stdio.h>

#define PI 3.1416

// ================= GLOBAL VARIABLES =================

float car1X = -120;
float car2X = -200;

float boatX = -20;

int signalState = 0;
int signalTimer = 0;

bool isNight = false;

// ================= CIRCLE =================

void drawCircle(float x, float y, float r)
{
    glBegin(GL_POLYGON);

    for(int i=0; i<100; i++)
    {
        float angle = 2 * PI * i / 100;

        glVertex2f(
            x + cos(angle) * r,
            y + sin(angle) * r
        );
    }

    glEnd();
}

// ================= SKY =================
void drawSky()
{
    if(isNight)
        glColor3f(0.02,0.02,0.12);
    else
        glColor3f(0.0,0.8,1.0);

    glBegin(GL_QUADS);

    glVertex2f(-100,40);
    glVertex2f(100,40);
    glVertex2f(100,100);
    glVertex2f(-100,100);

    glEnd();

    if(isNight)
        glColor3f(1,1,1);
    else
        glColor3f(1,1,0);

    drawCircle(70,80,6);

    if(isNight)
    {
        glColor3f(1,1,1);
        glPointSize(3);

        glBegin(GL_POINTS);

        for(int i=-90; i<90; i+=10)
        {
            glVertex2f(i,90);
            glVertex2f(i+5,75);
            glVertex2f(i+2,65);
        }

        glEnd();
    }
}

// ================= GROUND =================
void drawGround()
{
    if(isNight)
        glColor3f(0.0,0.35,0.0);
    else
        glColor3f(0.0,0.9,0.0);

    glBegin(GL_QUADS);

    glVertex2f(-100,-100);
    glVertex2f(100,-100);
    glVertex2f(100,40);
    glVertex2f(-100,40);

    glEnd();
}

// ================= RIVER =================
void drawRiver()
{
    if(isNight)
        glColor3f(0.0,0.2,0.4);
    else
        glColor3f(0.2,0.8,1.0);

    glBegin(GL_POLYGON);

    glVertex2f(-100,10);
    glVertex2f(-65,10);
    glVertex2f(-45,0);
    glVertex2f(-25,-10);
    glVertex2f(-45,-20);
    glVertex2f(-100,-20);

    glEnd();
}

// ================= TREE =================
void drawTree(float x,float y)
{
    glColor3f(0.5,0.25,0);

    glBegin(GL_QUADS);
    glVertex2f(x-2,y);
    glVertex2f(x+2,y);
    glVertex2f(x+2,y+20);
    glVertex2f(x-2,y+20);
    glEnd();

    if(isNight)
        glColor3f(0.0,0.35,0.0);
    else
        glColor3f(0.0,0.6,0.0);

    glBegin(GL_TRIANGLES);

    glVertex2f(x,y+35);
    glVertex2f(x-12,y+20);
    glVertex2f(x+12,y+20);

    glVertex2f(x,y+28);
    glVertex2f(x-10,y+12);
    glVertex2f(x+10,y+12);

    glVertex2f(x,y+22);
    glVertex2f(x-8,y+5);
    glVertex2f(x+8,y+5);

    glEnd();
}

// ================= HOUSE =================
void drawHouse()
{
    if(isNight)
        glColor3f(0.55,0.55,0.3);
    else
        glColor3f(1,1,0.5);

    glBegin(GL_QUADS);
    glVertex2f(20,-5);
    glVertex2f(55,-5);
    glVertex2f(55,25);
    glVertex2f(20,25);
    glEnd();

    glColor3f(1,0,0);
    glBegin(GL_TRIANGLES);
    glVertex2f(17,25);
    glVertex2f(58,25);
    glVertex2f(37.5,40);
    glEnd();
}

// ================= ROAD =================
void drawRoad()
{
    if(isNight)
        glColor3f(0.2,0.2,0.2);
    else
        glColor3f(0.9,0.9,0.9);

    glBegin(GL_QUADS);
    glVertex2f(-100,-50);
    glVertex2f(100,-50);
    glVertex2f(100,-15);
    glVertex2f(-100,-15);
    glEnd();
}

// ================= BOAT =================
void drawBoat()
{
    glPushMatrix();
    glTranslatef(boatX,0,0);

    glColor3f(0,0,0);

    glBegin(GL_POLYGON);
    glVertex2f(-75,-2);
    glVertex2f(-60,-2);
    glVertex2f(-65,-8);
    glVertex2f(-70,-8);
    glEnd();

    glPopMatrix();
}

// ================= TRAFFIC SIGNAL =================
void drawTrafficSignal()
{
    glColor3f(0.3,0.3,0.3);
    glBegin(GL_QUADS);
    glVertex2f(68,-15);
    glVertex2f(70,-15);
    glVertex2f(70,25);
    glVertex2f(68,25);
    glEnd();
}

// ================= CAR =================
void drawCar(float x,float y,float r,float g,float b)
{
    glPushMatrix();
    glTranslatef(x,y,0);

    glColor3f(r,g,b);
    glBegin(GL_QUADS);
    glVertex2f(-10,-38);
    glVertex2f(10,-38);
    glVertex2f(10,-25);
    glVertex2f(-10,-25);
    glEnd();

    glPopMatrix();
}

// ================= DISPLAY =================
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawSky();
    drawGround();
    drawRiver();

    drawBoat();

    // ❌ river side trees removed
    // drawTree(-55,-5);
    // drawTree(-25,-2);

    drawHouse();

    drawTree(5,-2);
    drawTree(80,-2);

    drawRoad();
    drawTrafficSignal();

    drawCar(car1X,0,1,1,0);
    drawCar(car2X,-10,0.2,0.5,1);

    glutSwapBuffers();
}

// ================= TIMER =================
void timer(int value)
{
    car1X += 0.6;
    car2X += 0.4;

    if(car1X > 130) car1X = -130;
    if(car2X > 130) car2X = -200;

    boatX += 0.05;
    if(boatX > 30) boatX = -20;

    glutPostRedisplay();
    glutTimerFunc(16,timer,0);
}

// ================= MAIN =================
int main(int argc,char** argv)
{
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1300,700);
    glutCreateWindow("DAY NIGHT PROJECT");

    glutDisplayFunc(display);
    glutTimerFunc(0,timer,0);

    glutMainLoop();
    return 0;
}