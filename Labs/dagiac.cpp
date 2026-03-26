#include <GL/freeglut.h>
#include <stdio.h>
#include <math.h>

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
// Bresenham tổng quát (vẽ đoạn thẳng)
// Dùng số nguyên → nhanh và chính xác
// =====================================
void drawLine(int x1, int y1, int x2, int y2)
{
    int dx = abs(x2 - x1);    // độ dài theo X
    int dy = abs(y2 - y1);    // độ dài theo Y

    // Xác định hướng đi
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    int err = dx - dy;        // sai số ban đầu

    while (true)
    {
        putPixel(x1, y1);     // vẽ điểm hiện tại

        // nếu tới điểm cuối thì dừng
        if (x1 == x2 && y1 == y2)
            break;

        int e2 = 2 * err;

        // di chuyển theo trục X
        if (e2 > -dy)
        {
            err -= dy;
            x1 += sx;
        }

        // di chuyển theo trục Y
        if (e2 < dx)
        {
            err += dx;
            y1 += sy;
        }
    }
}

// =====================================
// Hàm vẽ đa giác
// =====================================
void drawPolygon(int x[], int y[], int n)
{
    // Kiểm tra điều kiện
    if (n < 3)
    {
        printf("Khong phai da giac\n");
        return;
    }

    // =========================
    // Bước 1: nối các đỉnh liên tiếp
    // =========================
    for (int i = 0; i < n - 1; i++)
    {
        drawLine(x[i], y[i], x[i + 1], y[i + 1]);
    }

    // =========================
    // Bước 2: nối đỉnh cuối với đỉnh đầu
    // =========================
    drawLine(x[n - 1], y[n - 1], x[0], y[0]);
}

// =====================================
// Dữ liệu đa giác mẫu
// (5 đỉnh → 5 cạnh)
// =====================================
int x[] = {100, 200, 300, 250, 150};
int y[] = {100, 200, 150, 300, 250};
int n = 5;

// =====================================
// Hàm hiển thị
// =====================================
void display()
{
    glClear(GL_COLOR_BUFFER_BIT); // xóa màn hình

    glPointSize(3); // kích thước điểm

    glColor3f(0.0, 0.0, 1.0); // màu xanh

    drawPolygon(x, y, n); // vẽ đa giác

    glFlush(); // hiển thị
}

// =====================================
// Khởi tạo
// =====================================
void init()
{
    glClearColor(1, 1, 1, 1); // nền trắng

    glMatrixMode(GL_PROJECTION);

    // thiết lập hệ tọa độ
    gluOrtho2D(0, 500, 0, 500);
}

// =====================================
// Hàm main
// =====================================
int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitWindowSize(500, 500);

    glutCreateWindow("Ve da giac");

    init();

    glutDisplayFunc(display);

    glutMainLoop();

    return 0;
}