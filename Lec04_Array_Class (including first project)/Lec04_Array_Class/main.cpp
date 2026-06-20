#include <iostream>

using namespace std;

#define HEIGHT 8
#define WIDTH 8

class Image {
private:
    int img[HEIGHT][WIDTH];

public:
    Image(int input[HEIGHT][WIDTH]);  // 생성자
    int getMaxPixel();                // 멤버 함수
};

Image::Image(int input[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            img[i][j] = input[i][j];
        }
    }
}

int Image::getMaxPixel() {
    int max = img[0][0];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (img[i][j] > max) {
                max = img[i][j];
            }
        }
    }

    return max;
}

int imageData[HEIGHT][WIDTH] = {
  {10,30,55,80,120,160,200,230},
  {20,45,70,100,140,180,220,210},
  {35,60,90,130,170,210,240,190},
  {50,80,115,150,190,230,255,170},
  {40,65,100,140,175,215,235,150},
  {25,50,80,115,155,195,210,130},
  {15,35,60,90,130,165,185,110},
  {5,20,40,70,105,140,160,90}
};

int main() {
    Image imgObj(imageData);   // 객체 생성
    cout << "최대 화소 밝기: " << imgObj.getMaxPixel() << endl;

    return 0;
}