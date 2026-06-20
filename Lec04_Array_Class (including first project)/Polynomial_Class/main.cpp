#include "Polynomial.h"

int main() {
	Polynomial A, B, C;

	printf("A 다항식 입력\n");
	A.read();

	printf("\nB 다항식 입력\n");
	B.read();

	printf("\n--- 입력 결과 ---\n");
	A.display((char*)"A = ");
	B.display((char*)"B = ");

	// 다항식 덧셈 로직 실행
	C.add(A, B);

	printf("\nA + B = ");
	C.display();

	// 부호 변경 로직 실행
	printf("\n부호 변경 결과: ");
	C.negate();
	C.display();

	return 0;
}