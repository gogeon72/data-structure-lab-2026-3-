#ifndef COMPLEX_H
#define COMPLEX_H

#include <iostream>
#include <string>

class Complex {
private:
    double real; // 실수부
    double imag; // 허수부

public:
    // 생성자: 객체 생성 시 0으로 초기화
    Complex() : real(0), imag(0) {}

    // 값 설정 함수
    void set(double r, double i);

    // 입력 함수 (사용자로부터 실수/허수를 입력받음)
    void read(const char* msg);

    // 더하기 함수 (c = a + b)
    void add(Complex a, Complex b);

    // 출력 함수
    void print(const char* msg);
};

#endif