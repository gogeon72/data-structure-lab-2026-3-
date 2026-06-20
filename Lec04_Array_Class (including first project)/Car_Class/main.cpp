#include "SportsCar.h"
#include <cstdio>

int main() {
    // --- Car 테스트 ---
    printf("--- Car 테스트 ---\n");
    char carName[] = "BasicCar";
    Car myCar(10, carName, 1);
    myCar.display();
    printf("\n");

    // --- SportsCar 테스트 ---
    printf("--- SportsCar 테스트 ---\n");
    char sportsName[] = "Ferrari";
    SportsCar sCar(sportsName); // 초기 속도 0, 기어 1단

    // 1단 출력 (0km/h)
    sCar.changeGear(1);
    sCar.display();

    // 2단: 터보 가동 후 가속 (0 + 20 = 20km/h)
    printf("(터보 가동 후 가속)\n");
    sCar.setTurbo(true);
    sCar.speedUp();
    sCar.changeGear(2);
    sCar.display();

    // 3단: 터보 중지 후 가속 (20 + 5 = 25km/h)
    printf("(터보 중지 후 가속)\n");
    sCar.setTurbo(false);
    sCar.speedUp();
    sCar.changeGear(3);
    sCar.display();
    printf("\n");

    // --- 추가 기능 테스트 ---
    printf("--- 추가 기능 테스트 (디폴트 매개변수) ---\n");

    // 4단: 한 번 더 가속 후 기어 변경 (25 + 5 = 30km/h)
    sCar.speedUp();
    printf("기어를 4단으로 변경합니다.\n");
    sCar.changeGear(); // 디폴트 매개변수 g=4 적용

    sCar.display();    // [Ferrari] : 기어=4단 속도=30.0km/h 출력

    // 마지막 주소 출력
    sCar.whereAmI();

    return 0;
}