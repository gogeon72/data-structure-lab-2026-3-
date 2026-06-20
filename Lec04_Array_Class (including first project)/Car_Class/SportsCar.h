#ifndef SPORTSCAR_H
#define SPORTSCAR_H

#define _CRT_SECURE_NO_WARNINGS 
#include <cstdio>
#include <cstring>

class Car {
protected:
    int  speed;          // 속도 (private)
    char name[40];       // 이름 (private)
public:
    int  gear;           // 기어 (public)

    Car() {}             // 기본 생성자
    ~Car() {}            // 소멸자
    Car(int s, char* n, int g) // 매개변수가 있는 생성자
        : speed(s), gear(g) {  // 멤버 초기화 리스트 (멤버변수 초기화)
        strcpy(name, n);       // 생성자 함수 몸체 (name 멤버 초기화)
    }

    void changeGear(int g = 4) {  // 기어 단수를 변경하는 멤버 함수
        gear = g;
    }

    void speedUp() {            // 속도를 5씩 증가 멤버 함수
        speed += 5;
    }

    void display() {            // 자동차의 정보를 화면에 출력함.
        printf("[%s] : 기어=%d단 속도=%dkm/h\n", name, gear, speed);
    }

    void whereAmI() { printf("객체 주소 = %p\n", this); }
};

// 스포츠카 클래스 (자식 클래스) : 자동차 클래스에 터보 기능 추가
class SportsCar : public Car
{
public:
    bool bTurbo;               // 터보 장치 ON?
    void setTurbo(bool bTur) { bTurbo = bTur; }
    void speedUp() {           // 터보가 ON이 되어 있으면 가속이 빨리됨
        if (bTurbo) speed += 20;
        else Car::speedUp();
    }

    // main에서 사용하기 위해 추가된 생성자 
    SportsCar(char* n) : Car(0, n, 1) { bTurbo = false; }
};

#endif