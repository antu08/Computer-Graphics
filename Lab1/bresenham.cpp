#include <GL/glut.h>
#include <cmath>

// Line endpoints (safe variable names)
int xStart = 100, yStart = 100;
int xEnd   = 400, yEnd   = 300;

void drawLineBresenham()
{
    int dx = abs(xEnd - xStart);
    int dy = abs(yEnd - yStart);

    int sx = (xStart < xEnd) ? 1 : -1;
    int sy = (yStart < yEnd) ? 1 : -1;

    int err = dx - dy;

    int x = xStart;
    int y = yStart;

    glBegin(GL_POINTS);
    while (true)
    {
        glVertex2i(x, y);

        if (x == xEnd && y == yEnd)
            break;

        int e2 = 2 * err;

        if (e2 > -dy)
        {
            err -= dy;
            x += sx;
        }

        if (e2 < dx)
        {
            err += dx;
            y += sy;
        }
    }
    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.0, 0.0, 1.0);   // Blue line
    glPointSize(2.0);

    drawLineBresenham();

    glFlush();
}

void init()
{
    glClearColor(1.0, 1.0, 1.0, 1.0);  // White background

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Bresenham Line Drawing Algorithm");

    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
