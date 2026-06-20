#ifndef SRCHAMGRAPH_H
#define SRCHAMGRAPH_H

#include "AdjMatGraph.h" // 반드시 부모 클래스 파일이 포함되어야 합니다.

class SrchAMGraph : public AdjMatGraph {
    bool visited[MAX_VTXS];

public:
    void resetVisited() {
        for (int i = 0; i < size; i++)
            visited[i] = false;
    }

    bool isLinked(int u, int v) {
        return getEdge(u, v) != 0;
    }

    void DFS(int v) {
        visited[v] = true;
        printf("%c ", getVertex(v));

        for (int w = 0; w < size; w++) {
            if (isLinked(v, w) && visited[w] == false) {
                DFS(w);
            }
        }
    }
};

#endif