#include <QApplication>
#include "MainWindow.h"

// 프로그램의 진입점
int main(int argc, char *argv[]) {
    // Qt 애플리케이션 객체를 생성. 인자(argc, argv)는 커맨드라인 옵션을 처리함
    QApplication app(argc, argv);

    // MainWindow 인스턴스를 생성
    // 여기서 생성자와 함께 initData()와 setupUI()가 호출되어 데이터와 화면이 준비됨
    MainWindow window;

    // 윈도우를 화면에 표시
    window.show();

    // 애플리케이션의 이벤트 루프를 시작
    // 사용자의 클릭 등 다양한 이벤트를 대기하고 처리
    return app.exec();
}