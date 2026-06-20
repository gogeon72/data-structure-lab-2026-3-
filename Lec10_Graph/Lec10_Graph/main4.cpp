#include "WGraphDijkstra.h"

int main() {
    WGraphDijkstra g;

    // 그래프 데이터 로드
    g.load("graph_sp.txt");

    printf("Shortest Path By Dijkstra Algorithm\n");
    g.ShortestPath(0); // 0번 노드에서 시작하는 최단 경로 탐색

    return 0;
}