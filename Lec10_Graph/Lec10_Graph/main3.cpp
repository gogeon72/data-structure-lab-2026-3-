#include "WGraph.h" 

int main() {
    WGraph g;

    // 1. 정점 추가
    g.insertVertex('A'); // 0
    g.insertVertex('B'); // 1
    g.insertVertex('C'); // 2

    // 2. 가중치 간선 추가 (u, v, weight)
    g.insertEdge(0, 1, 10); // A-B 가중치 10
    g.insertEdge(1, 2, 20); // B-C 가중치 20
    g.insertEdge(0, 2, 30); // A-C 가중치 30

    // 3. 그래프 출력 (제대로 들어갔는지 확인)
    printf("가중치 그래프 상태 출력:\n");
    g.display();

    // 4. 특정 간선 확인
    if (g.hasEdge(0, 1)) {
        printf("\n정점 A와 B 사이에 간선이 존재합니다.\n");
    }

    return 0;
}
