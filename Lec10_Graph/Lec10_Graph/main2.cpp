#include "SrchAMGraph.h"

void main() {
    SrchAMGraph g;

    // "graph.txt" 파일로부터 그래프 데이터 로드
    // (파일에는 정점 개수와 인접 행렬 정보가 저장되어 있어야 합니다)
    g.load("graph.txt");

    printf("그래프(graph.txt) 로드 완료\n");
    g.display();

    printf("\nDFS 탐색 결과 ==> ");
    g.resetVisited(); // 탐색 전 방문 기록 초기화
    g.DFS(0);         // 0번 정점(예: 'A')에서 탐색 시작
    printf("\n");
}