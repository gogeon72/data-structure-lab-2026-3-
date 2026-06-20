#include <cstdio>
#include <cstdlib>
#include <cstring>

const int MAX_STACK_SIZE = 20;
const int MAX_STRING = 100;

// 오류 처리 함수
inline void error(const char* message) {
    printf("%s\n", message);
    exit(1);
}

// --- Student 클래스 ---
class Student {
    int id;                      // 학번
    char name[MAX_STRING];       // 이름
    char dept[MAX_STRING];       // 소속 학과

public:
    Student(int i = 0, const char* n = "", const char* d = "") {
        set(i, n, d);
    }

    void set(int i, const char* n, const char* d) {
        id = i;
        strcpy_s(name, MAX_STRING, n);
        strcpy_s(dept, MAX_STRING, d);
    }

    void display() {
        printf("  학번:%-15d 성명:%-10s 학과:%-20s\n", id, name, dept);
    }
};

// --- ArrayStack 클래스 (StudentStack) ---
class StudentStack {
    int top;                        // 요소의 개수 (인덱스)
    Student data[MAX_STACK_SIZE];   // Student 객체 배열

public:
    StudentStack() { top = -1; }    // 생성자: top을 -1로 초기화
    ~StudentStack() {}              // 소멸자

    bool isEmpty() { return top == -1; }
    bool isFull() { return top == MAX_STACK_SIZE - 1; }

    // 삽입 연산
    void push(Student e) {
        if (isFull()) error("스택 포화 에러");
        data[++top] = e;
    }

    // 삭제 연산
    Student pop() {
        if (isEmpty()) error("스택 공백 에러");
        return data[top--];
    }

    // 피크 연산
    Student peek() {
        if (isEmpty()) error("스택 공백 에러");
        return data[top];
    }

    // 스택 내용 출력
    void display() {
        printf("[전체 학생의 수 = %2d] ==>\n", top + 1);
        for (int i = 0; i <= top; i++) {
            data[i].display();
        }
        printf("\n");
    }
};
