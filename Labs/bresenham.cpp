#include <GL/freeglut.h>
#include <stdio.h>

// =====================================
// Hàm vẽ 1 điểm
// =====================================
void putPixel(int x, int y)
{
    glBegin(GL_POINTS);       // bắt đầu vẽ điểm
    glVertex2i(x, y);         // tọa độ (x, y)
    glEnd();                  // kết thúc
}

// =====================================
// Thuật toán Bresenham (đơn giản)
// Chỉ áp dụng: 0 < slope < 1 (Dy < Dx)
// =====================================
void Bresenham(int x1, int y1, int x2, int y2)
{
    // Bước 1: Tính độ chênh lệch
    int Dx = x2 - x1;
    int Dy = y2 - y1;

    // Bước 2: Khởi tạo biến quyết định
    int p = 2 * Dy - Dx;

    // Bước 3: Điểm bắt đầu
    int x = x1;
    int y = y1;

    printf("Cac diem ve duoc (Bresenham):\n");

    // In và vẽ điểm đầu
    printf("(%d, %d)\n", x, y);
    putPixel(x, y);

    // =====================================
    // Bước 4: Lặp theo trục x 
    // =====================================
    while (x < x2)
    {
        x++; // tăng x

        // Kiểm tra biến quyết định
        if (p < 0)
        {
            // Chọn điểm E (đi ngang)
            p = p + 2 * Dy;
        }
        else
        {
            // Chọn điểm NE (đi chéo)
            y++;
            p = p + 2 * (Dy - Dx);
        }

        // Vẽ điểm
        putPixel(x, y);

        // In tọa độ
        printf("(%d, %d)\n", x, y);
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

    // Vẽ đoạn thẳng
    Bresenham(100, 100, 400, 300);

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

    glutCreateWindow("Thuat toan Bresenham");

    init();

    glutDisplayFunc(display);

    glutMainLoop();

    return 0;
}