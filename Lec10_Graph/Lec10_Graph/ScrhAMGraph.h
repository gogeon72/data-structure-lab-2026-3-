#pragma once
#include "AdjMatGraph.h" 

class SrchAMGraph : public AdjMatGraph {
    bool visited[MAX_VTXS]; // 정점의 방문 여부를 저장하는 배열

public:
    // 모든 정점을 방문하지 않은 상태(false)로 초기화
    void resetVisited() {
        for (int i = 0; i < size; i++)
            visited[i] = false;
    }

    // 두 정점 u와 v가 연결되어 있는지 확인
    bool isLinked(int u, int v) {
        return getEdge(u, v) != 0;
    }

    // 깊이 우선 탐색(DFS) 함수
    void DFS(int v) {
        visited[v] = true;              // 현재 정점을 방문 처리
        printf("%c ", getVertex(v));    // 방문한 정점 이름 출력

        // 현재 정점 v와 연결된 모든 정점 w를 순회
        for (int w = 0; w < size; w++) {
            // 정점 w가 연결되어 있고(isLinked) 아직 방문하지 않았다면(visited==false)
            if (isLinked(v, w) && visited[w] == false) {
                DFS(w); // 순환 호출(Recursion)을 통해 깊이 탐색
            }
        }
    }
};