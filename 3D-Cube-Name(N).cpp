
#include<windows.h>
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <stdlib.h>

float degreeX = 0;
float degreeY = 0;
float degreeZ = 0;

/* Draw a rectangular cuboid */

void drawCuboid(float width, float height, float depth)
{
    glPushMatrix();

    glScalef(width, height, depth);
    glTranslatef(-0.5, -0.5, -0.5);

    glBegin(GL_QUADS);

    // Front (Red)
    glColor3f(1,0,0);
    glVertex3f(0,1,0);
    glVertex3f(1,1,0);
    glVertex3f(1,0,0);
    glVertex3f(0,0,0);

    // Left (Yellow)
    glColor3f(1,1,0);
    glVertex3f(0,1,1);
    glVertex3f(0,1,0);
    glVertex3f(0,0,0);
    glVertex3f(0,0,1);

    // Back (Blue)
    glColor3f(0,0,1);
    glVertex3f(1,1,1);
    glVertex3f(0,1,1);
    glVertex3f(0,0,1);
    glVertex3f(1,0,1);

    // Right (Green)
    glColor3f(0,1,0);
    glVertex3f(1,1,0);
    glVertex3f(1,1,1);
    glVertex3f(1,0,1);
    glVertex3f(1,0,0);

    // Bottom (Magenta)
    glColor3f(1,0,1);
    glVertex3f(1,0,1);
    glVertex3f(0,0,1);
    glVertex3f(0,0,0);
    glVertex3f(1,0,0);

    // Top (Cyan)
    glColor3f(0,1,1);
    glVertex3f(1,1,0);
    glVertex3f(0,1,0);
    glVertex3f(0,1,1);
    glVertex3f(1,1,1);

    glEnd();

    glPopMatrix();
}


/* Draw 3D Letter N using 3 cuboids */

void letterN()
{
    // 1. Left vertical cuboid
    glPushMatrix();
    glTranslatef(-0.85, 0, 0);
    drawCuboid(0.35, 2.2, 0.4);
    glPopMatrix();

    // 2. Right vertical cuboid
    glPushMatrix();
    glTranslatef(0.85, 0, 0);
    drawCuboid(0.35, 2.2, 0.4);
    glPopMatrix();

    // 3. Diagonal cuboid
    glPushMatrix();
    glTranslatef(0, 0, 0);
    glRotatef(45, 0, 0, 1);
    drawCuboid(0.35, 2.55, 0.4);
    glPopMatrix();
}


/* Resize function */

static void resize(int width, int height)
{
    const float ar = (float) width / (float) height;

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glFrustum(-ar, ar, -1.0, 1.0, 2.0, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


/* Display function */

static void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glPushMatrix();

    glTranslatef(0, 0, -7);

    glRotatef(degreeX, 1, 0, 0);
    glRotatef(degreeY, 0, 1, 0);
    glRotatef(degreeZ, 0, 0, 1);

    letterN();

    glPopMatrix();

    glutSwapBuffers();
}


/* Keyboard controls */

static void key(unsigned char key, int x, int y)
{
    switch (key)
    {
        case 27:
        case 'q':
            exit(0);
            break;

        case 'a':
            degreeX += 2.5;
            break;

        case 'b':
            degreeX -= 2.5;
            break;

        case 'c':
            degreeY += 2.5;
            break;

        case 'd':
            degreeY -= 2.5;
            break;

        case 'e':
            degreeZ += 2.5;
            break;

        case 'f':
            degreeZ -= 2.5;
            break;
    }

    glutPostRedisplay();
}


/* Idle function */

static void idle(void)
{
    glutPostRedisplay();
}


/* Main function */

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);

    glutInitWindowSize(640, 480);
    glutInitWindowPosition(10, 10);

    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);

    glutCreateWindow("3D Letter N");

    glutReshapeFunc(resize);
    glutDisplayFunc(display);
    glutKeyboardFunc(key);
    glutIdleFunc(idle);

    glClearColor(1, 1, 1, 1);

    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    glEnable(GL_DEPTH_TEST);

    glutMainLoop();

    return EXIT_SUCCESS;
}
