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
// Vẽ 8 điểm đối xứng của đường tròn
// (tận dụng tính đối xứng để vẽ nhanh)
// =====================================
void draw8(int xc, int yc, int x, int y)
{
    putPixel(xc + x, yc + y);
    putPixel(xc - x, yc + y);
    putPixel(xc + x, yc - y);
    putPixel(xc - x, yc - y);
    putPixel(xc + y, yc + x);
    putPixel(xc - y, yc + x);
    putPixel(xc + y, yc - x);
    putPixel(xc - y, yc - x);

    // In ra (chỉ in 4 điểm chính cho gọn)
    printf("(%d,%d) ", xc + x, yc + y);
    printf("(%d,%d) ", xc - x, yc + y);
    printf("(%d,%d) ", xc + x, yc - y);
    printf("(%d,%d)\n", xc - x, yc - y);
}

// =====================================
// Thuật toán Midpoint Circle
// =====================================
void MidpointCircle(int xc, int yc, int R)
{
    // Bước 1: khởi tạo
    int x = 0;
    int y = R;

    // Biến quyết định ban đầu
    int p = 1 - R;

    printf("Cac diem ve duoc (Hinh tron):\n");

    // Vẽ điểm đầu tiên
    draw8(xc, yc, x, y);

    // =====================================
    // Bước 2: Lặp 
    // =====================================
    while (x < y)
    {
        x++; // tăng x

        if (p < 0)
        {
            // Chọn điểm E (đi ngang)
            p = p + 2 * x + 1;
        }
        else
        {
            // Chọn điểm SE (đi chéo xuống)
            y--;
            p = p + 2 * (x - y) + 1;
        }

        // Vẽ 8 điểm đối xứng
        draw8(xc, yc, x, y);
    }
}

// =====================================
// Hàm hiển thị
// =====================================
void display()
{
    glClear(GL_COLOR_BUFFER_BIT); // xóa màn hình

    glPointSize(5); // kích thước điểm

    // Màu đỏ
    glColor3f(1.0, 0.0, 0.0);

    // Vẽ hình tròn tâm (250,250), bán kính 100
    MidpointCircle(250, 250, 100);

    glFlush(); // hiển thị
}

// =====================================
// Khởi tạo
// =====================================
void init()
{
    glClearColor(1, 1, 1, 1); // nền trắng

    glMatrixMode(GL_PROJECTION);

    // Thiết lập hệ tọa độ 2D
    gluOrtho2D(0, 500, 0, 500);
}

// =====================================
// Hàm main
// =====================================
int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitWindowSize(500, 500);

    glutCreateWindow("Midpoint Circle");

    init();

    glutDisplayFunc(display);

    glutMainLoop();

    return 0;
}