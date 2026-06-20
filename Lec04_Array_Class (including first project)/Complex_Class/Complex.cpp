#include "Complex.h"
#include <iostream>

using namespace std;

// 값을 직접 설정
void Complex::set(double r, double i) {
    real = r;
    imag = i;
}

// 사용자로부터 입력받음
void Complex::read(const char* msg) {
    cout << msg << " [실수 허수] 순으로 입력: ";
    cin >> real >> imag;
}

// 두 복소수의 합을 현재 객체에 저장
void Complex::add(Complex a, Complex b) {
    real = a.real + b.real;
    imag = a.imag + b.imag;
}

// 복소수 형태(a + bi)로 출력
void Complex::print(const char* msg) {
    cout << msg << real;
    if (imag >= 0) cout << " + " << imag << "i" << endl;
    else cout << " - " << -imag << "i" << endl; // 허수부가 음수일 때 처리
}