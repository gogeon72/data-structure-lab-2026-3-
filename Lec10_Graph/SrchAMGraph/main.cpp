#define _CRT_SECURE_NO_WARNINGS // C4996 오류 방지
#include <iostream>
#include "SrchAMGraph.h"

int main() { // 'void main' 대신 'int main' 권장 (C4326 오류 방지)
    SrchAMGraph g;

    // 데이터 수동 입력 (load 함수가 없다면)
    g.insertVertex('A'); g.insertVertex('B'); g.insertVertex('C');
    g.insertEdge(0, 1); // A-B
    g.insertEdge(1, 2); // B-C

    printf("그래프 상태:\n");
    g.display();

    printf("\nDFS 탐색 결과 ==> ");
    g.resetVisited();
    g.DFS(0);
    printf("\n");

    return 0;
}