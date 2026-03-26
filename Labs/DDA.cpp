#include <GL/freeglut.h>
#include <math.h>
#include <stdio.h>

// =====================================
// Hàm vẽ 1 điểm trên màn hình
// =====================================
void putPixel(int x, int y)
{
    glBegin(GL_POINTS);       // bắt đầu vẽ điểm
    glVertex2i(x, y);         // xác định tọa độ điểm
    glEnd();                  // kết thúc vẽ
}

// =====================================
// Thuật toán DDA (Digital Differential Analyzer)
// Vẽ đoạn thẳng từ (x1, y1) đến (x2, y2)
// =====================================
void DDA(int x1, int y1, int x2, int y2)
{
    // Bước 1: Tính độ chênh lệch
    int Dx = x2 - x1;   // độ dài theo trục X
    int Dy = y2 - y1;   // độ dài theo trục Y

    // Bước 2: Tính hệ số góc
    float k = (float)Dy / Dx;

    // Bước 3: Khởi tạo điểm đầu
    float x = x1;
    float y = y1;

    printf("Cac diem ve duoc (DDA):\n");

    // In và vẽ điểm đầu
    printf("(%.0f, %.0f)\n", x, y);
    putPixel(x, round(y));

    // =====================================
    // Bước 4: Lặp 
    // =====================================
    // Điều kiện: x < x2 (vẽ từ trái sang phải)
    while (x < x2)
    {
        // Tăng x lên 1 đơn vị
        x = x + 1;

        // Tính y theo hệ số góc
        y = y + k;

        // Vẽ điểm (làm tròn y)
        putPixel(x, round(y));

        // In tọa độ ra console
        printf("(%.0f, %.0f)\n", x, round(y));
    }
}

// =====================================
// Hàm hiển thị
// =====================================
void display()
{
    glClear(GL_COLOR_BUFFER_BIT); // xóa màn hình

    glPointSize(5); // kích thước điểm

    // Chọn màu xanh
    glColor3f(0.0, 0.0, 1.0);

    // Gọi hàm DDA để vẽ đường thẳng
    DDA(100, 300, 400, 200);

    glFlush(); // hiển thị
}

// =====================================
// Hàm khởi tạo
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

    glutInitWindowSize(500, 500); // kích thước cửa sổ

    glutCreateWindow("Thuat toan DDA");

    init(); // khởi tạo

    glutDisplayFunc(display); // gọi hàm vẽ

    glutMainLoop(); // vòng lặp chính

    return 0;
}