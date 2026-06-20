#ifndef WGRAPH_H
#define WGRAPH_H

#include "AdjMatGraph.h" 
#include <cstdio>

#define INF 9999 // 간선이 없을 때의 가중치

class WGraph : public AdjMatGraph {
public:
    // 가중치가 포함된 간선 삽입 연산
    void insertEdge(int u, int v, int weight) {
        if (weight > INF) weight = INF;
        setEdge(u, v, weight);
        setEdge(v, u, weight); // 무방향 그래프일 경우
    }

    // 간선 존재 여부 확인
    bool hasEdge(int i, int j) {
        return getEdge(i, j) < INF;
    }

    // 파일로부터 그래프 데이터 로드
    void load(char* filename) {
        FILE* fp = fopen(filename, "r");
        if (fp != NULL) {
            int n, val;
            fscanf(fp, "%d", &n); // 정점의 개수 읽기
            for (int i = 0; i < n; i++) {
                char str[80];
                fscanf(fp, "%s", str); // 정점 이름 읽기
                insertVertex(str[0]);
                for (int j = 0; j < n; j++) {
                    fscanf(fp, "%d", &val); // 가중치 읽기
                    if (i != j && val < INF) {
                        insertEdge(i, j, val);
                    }
                }
            }
            fclose(fp);
        }
        else {
            printf("파일을 열 수 없습니다: %s\n", filename);
        }
    }
};

#endif