#include <GL/freeglut.h>

void draw(void) {
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1.0, 0.0, 0.0);

    glBegin(GL_LINES);
        glVertex2f(0.0, 0.0);
        glVertex2f(0.5, 0.0);
    glEnd();

    glFlush();
}

int main(int argc, char** argv) {

    glutInit(&argc, argv); // 👈 BẮT BUỘC

    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);

    glutCreateWindow("hello");

    glClearColor(0.0, 0.0, 0.0, 0.0);

    glutDisplayFunc(draw);

    glutMainLoop();

    return 0;
}