#include <GL/freeglut.h>
#include <stdio.h>

// =====================================
// Hàm vẽ 1 điểm
// =====================================
void putPixel(int x, int y)
{
    glBegin(GL_POINTS);       // bắt đầu vẽ điểm
    glVertex2i(x, y);         // tọa độ điểm
    glEnd();                  // kết thúc
}

// =====================================
// Vẽ 4 điểm đối xứng của ellipse
// =====================================
void draw4(int xc, int yc, int x, int y)
{
    putPixel(xc + x, yc + y);
    putPixel(xc - x, yc + y);
    putPixel(xc + x, yc - y);
    putPixel(xc - x, yc - y);

    // In tọa độ
    printf("(%d,%d) ", xc + x, yc + y);
    printf("(%d,%d) ", xc - x, yc + y);
    printf("(%d,%d) ", xc + x, yc - y);
    printf("(%d,%d)\n", xc - x, yc - y);
}

// =====================================
// Thuật toán Midpoint Ellipse
// =====================================
void MidpointEllipse(int xc, int yc, int a, int b)
{
    float d;
    int x = 0;
    int y = b;

    printf("Cac diem ve duoc (Ellipse):\n");

    // =========================
    // MIỀN 1 
    // Điều kiện: b²x <= a²y
    // =========================

    // Giá trị ban đầu
    d = b*b - a*a*b + (a*a)/4;

    while (b*b*x <= a*a*y)
    {
        draw4(xc, yc, x, y);

        if (d < 0)
        {
            // Chọn điểm E (đi ngang)
            d += b*b*(2*x + 3);
        }
        else
        {
            // Chọn điểm SE (đi chéo xuống)
            d += b*b*(2*x + 3) + a*a*(-2*y + 2);
            y--;
        }
        x++;
    }

    // =========================
    // MIỀN 2
    // Điều kiện: y >= 0
    // =========================

    // Tính lại biến quyết định
    d = b*b*(x + 0.5)*(x + 0.5) 
      + a*a*(y - 1)*(y - 1) 
      - a*a*b*b;

    while (y >= 0)
    {
        draw4(xc, yc, x, y);

        if (d > 0)
        {
            // Chọn điểm S (đi xuống)
            d += a*a*(-2*y + 3);
        }
        else
        {
            // Chọn điểm SE (đi chéo)
            d += b*b*(2*x + 2) + a*a*(-2*y + 3);
            x++;
        }
        y--;
    }
}

// =====================================
// Hàm hiển thị
// =====================================
void display()
{
    glClear(GL_COLOR_BUFFER_BIT); // xóa màn hình

    glPointSize(5); // kích thước điểm

    glColor3f(1.0, 0.0, 0.0); // màu đỏ

    // Vẽ ellipse tâm (250,250)
    // a: bán trục lớn, b: bán trục nhỏ
    MidpointEllipse(250, 250, 150, 100);

    glFlush(); // hiển thị
}

// =====================================
// Khởi tạo
// =====================================
void init()
{
    glClearColor(1, 1, 1, 1); // nền trắng

    glMatrixMode(GL_PROJECTION);

    // Hệ tọa độ 2D
    gluOrtho2D(0, 500, 0, 500);
}

// =====================================
// Hàm main
// =====================================
int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitWindowSize(500, 500);

    glutCreateWindow("Midpoint Ellipse");

    init();

    glutDisplayFunc(display);

    glutMainLoop();

    return 0;
}