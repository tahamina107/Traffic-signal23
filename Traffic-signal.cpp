#include <GL/glut.h>
#include <cmath>
#include <cstdlib>

float carX = -150;
int signalState = 0;
// 0 = Green, 1 = Red, 2 = Green again

int waitCount = 0;

void circle(float x, float y, float r) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for(int i = 0; i <= 100; i++) {
        float a = 2 * 3.14159f * i / 100;
        glVertex2f(x + cos(a)*r, y + sin(a)*r);
    }
    glEnd();
}

void rectangle(float x1, float y1,
               float x2, float y2) {
    glBegin(GL_QUADS);
    glVertex2f(x1,y1);
    glVertex2f(x2,y1);
    glVertex2f(x2,y2);
    glVertex2f(x1,y2);
    glEnd();
}

void drawCar() {
    glPushMatrix();
    glTranslatef(carX, 0, 0);

    // Car body
    glColor3f(1.0, 0.05, 0.02);
    glBegin(GL_POLYGON);
    glVertex2f(100,155);
    glVertex2f(110,185);
    glVertex2f(145,205);
    glVertex2f(220,205);
    glVertex2f(260,180);
    glVertex2f(280,175);
    glVertex2f(285,155);
    glEnd();

    // Windows
    glColor3f(0.8,0.9,1.0);
    glBegin(GL_POLYGON);
    glVertex2f(145,190);
    glVertex2f(160,202);
    glVertex2f(205,202);
    glVertex2f(225,180);
    glVertex2f(145,180);
    glEnd();

    // Wheels
    glColor3f(0,0,0);
    circle(140,150,17);
    circle(250,150,17);

    // Wheel centers
    glColor3f(0.4,0.4,0.4);
    circle(140,150,7);
    circle(250,150,7);

    glPopMatrix();
}

void drawTrafficLight() {
    // Signal pole
    glColor3f(0.65,0.62,0.35);
    rectangle(520,280,570,460);
    rectangle(535,230,555,280);
    rectangle(505,220,585,235);

    // Red light
    if(signalState == 1)
        glColor3f(1,0,0);
    else
        glColor3f(0.25,0,0);

    rectangle(530,420,560,445);

    // Yellow light
    glColor3f(0.1,0.1,0.1);
    rectangle(530,385,560,410);

    // Green light
    if(signalState != 1)
        glColor3f(0,1,0);
    else
        glColor3f(0,0.2,0);

    rectangle(530,350,560,375);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Sky
    glColor3f(0.01,0.02,0.15);
    rectangle(0,270,800,600);

    // Ground
    glColor3f(0.08,0.12,0.08);
    rectangle(0,120,800,270);

    // Road
    glColor3f(0.25,0.25,0.25);
    rectangle(0,140,800,220);

    // Road divider
    glColor3f(1,1,1);
    for(int i=0; i<800; i+=35)
        rectangle(i,178,i+18,182);

    // Bottom road border
    glColor3f(0.55,0.55,0.55);
    rectangle(0,120,800,140);

    drawTrafficLight();
    drawCar();

    // Stop line
    glColor3f(1,1,1);
    rectangle(420,140,424,220);

    glutSwapBuffers();
}

void update(int value) {

    if(signalState == 0) {
        carX += 2.0f;

        // Car reaches stop lines
        if(carX >= 270) {
            carX = 270;
            signalState = 1;
            waitCount = 0;
        }
    }

    else if(signalState == 1) {
        waitCount++;

        // Red light for about 3 seconds
        if(waitCount >= 180) {
            signalState = 2;
        }
    }

    else if(signalState == 2) {
        carX += 3.0f;

        // Reset after car leaves
        if(carX > 850) {
            carX = -150;
            signalState = 0;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void init() {
    glClearColor(0,0,0,1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0,800,0,600);
}

int main(int argc, char** argv) {

    glutInit(&argc,argv);

    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB
    );

    glutInitWindowSize(800,600);
    glutInitWindowPosition(100,50);

    glutCreateWindow(
        "OpenGL Traffic Signal Simulation"
    );

    init();

    glutDisplayFunc(display);
    glutTimerFunc(16,update,0);

    glutMainLoop();

    return 0;
}
