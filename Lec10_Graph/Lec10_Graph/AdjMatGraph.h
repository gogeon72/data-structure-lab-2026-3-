#ifndef AdJMATGRAPH_H
#define ADJMATGRAPH_H

#include <iostream>
#include <cstdio>

const int MAX_VTXS = 256; // 최대 정점 개수

class AdjMatGraph {
protected:
    int size;                   // 정점의 개수
    char vertices[MAX_VTXS];    // 정점의 이름 배열
    int adj[MAX_VTXS][MAX_VTXS]; // 인접 행렬

public:
    AdjMatGraph() { reset(); }

    // 그래프 초기화
    void reset() {
        size = 0;
        for (int i = 0; i < MAX_VTXS; i++)
            for (int j = 0; j < MAX_VTXS; j++)
                adj[i][j] = 0;
    }

    bool isEmpty() { return size == 0; }
    bool isFull() { return size >= MAX_VTXS; }

    // 정점 삽입
    void insertVertex(char name) {
        if (!isFull()) vertices[size++] = name;
        else printf("Error: 그래프 정점 개수 초과\n");
    }

    // 간선 삽입 (무방향 그래프)
    void insertEdge(int u, int v) {
        setEdge(u, v, 1);
        setEdge(v, u, 1);
    }

    void setEdge(int i, int j, int val) { adj[i][j] = val; }
    char getVertex(int i) { return vertices[i]; }
    int getEdge(int i, int j) { return adj[i][j]; }

    // 그래프 정보 출력
    void display(FILE* fp = stdout) {
        fprintf(fp, "%d\n", size);
        for (int i = 0; i < size; i++) {
            fprintf(fp, "%c ", getVertex(i));
            for (int j = 0; j < size; j++)
                fprintf(fp, " %3d", getEdge(i, j));
            fprintf(fp, "\n");
        }
    }
};

#endif