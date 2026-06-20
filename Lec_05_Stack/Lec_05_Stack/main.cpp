#include "StudentStack.h"

int main() {
    StudentStack stack;

    // 무명 객체를 생성하여 push
    stack.push(Student(2015130007, "홍길동", "컴퓨터공학과"));
    stack.push(Student(2015130100, "이순신", "기계공학과"));
    stack.push(Student(2015130135, "황희", "법학과"));

    // 현재 스택 상태 출력
    stack.display();

    // 하나 삭제 (pop)
    stack.pop();

    // 삭제 후 상태 출력
    stack.display();

    return 0;
}