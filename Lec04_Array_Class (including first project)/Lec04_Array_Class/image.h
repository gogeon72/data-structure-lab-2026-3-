#ifndef IMAGE_H
#define IMAGE_H

#define HEIGHT 8
#define WIDTH 8

class Image {
private:
    int img[HEIGHT][WIDTH];

public:
    Image(int input[HEIGHT][WIDTH]);  // 생성자
    int getMaxPixel();                // 멤버 함수
};

#endif