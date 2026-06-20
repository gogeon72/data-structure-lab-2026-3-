#include "AdjMatGraph.h"

void main() {
    AdjMatGraph g;

    // 정점 삽입: A, B, C, D
    for (int i = 0; i < 4; i++) {
        g.insertVertex('A' + i);
    }

    // 간선 삽입
    g.insertEdge(0, 1); // A-B
    g.insertEdge(0, 3); // A-D
    g.insertEdge(1, 2); // B-C
    g.insertEdge(1, 3); // B-D
    g.insertEdge(2, 3); // C-D

    printf("인접 행렬로 표현한 그래프\n");
    g.display();
}



