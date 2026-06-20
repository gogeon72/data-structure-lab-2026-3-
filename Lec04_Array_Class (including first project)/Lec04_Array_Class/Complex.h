#pragma once
#include <cstdio>

class Complex {
	double real;
	double imag;

public:
	// 값 설정
	void set(double r, double i) {
		real = r;
		imag = i;
	}

	// 입력
	void read(const char* msg = "복소수 = ") {
		printf("%s ", msg);
		scanf_s("%lf %lf", &real, &imag);   // \t 제거 
	}

	// 출력
	void print(const char* msg = "복소수 = ") {
		printf("%s %4.2f + %4.2fi\n", msg, real, imag);
	}

	// 덧셈
	void add(Complex x, Complex y) {
		real = x.real + y.real;
		imag = x.imag + y.imag;
	}

	// 뺄셈
	void sub(Complex x, Complex y) {
		real = x.real - y.real;
		imag = x.imag - y.imag;
	}

	// 곱셈
	void mul(Complex x, Complex y) {
		real = x.real * y.real - x.imag * y.imag;
		imag = x.real * y.imag + x.imag * y.real;
	}
};