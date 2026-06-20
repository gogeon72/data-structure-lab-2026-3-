#include <iostream>
#include <stack>
#include <cstdio>
#include "Location2D.h"

using namespace std;

const int MAZE_SIZE = 6;
// 미로 맵 데이터 (0:길, 1:벽, e:입구, x:출구)
char map[MAZE_SIZE][MAZE_SIZE] = {
    {'1', '1', '1', '1', '1', '1'},
    {'e', '0', '1', '0', '0', '1'},
    {'1', '0', '0', '0', '1', '1'},
    {'1', '0', '1', '0', '1', '1'},
    {'1', '0', '1', '0', '0', 'x'},
    {'1', '1', '1', '1', '1', '1'}
};

// 해당 좌표가 이동 가능한지 검사하는 함수
bool isValidLoc(int r, int c) {
    if (r < 0 || c < 0 || r >= MAZE_SIZE || c >= MAZE_SIZE) return false;
    return (map[r][c] == '0' || map[r][c] == 'x' || map[r][c] == 'e');
}

int main() {
    stack<Location2D> locStack;
    Location2D entry(1, 0); // 입구 좌표
    locStack.push(entry);

    printf("미로 탐색 경로:\n");

    while (!locStack.empty()) {
        Location2D here = locStack.top();
        locStack.pop();

        int r = here.row;
        int c = here.col;

        printf("(%d,%d) ", r, c);

        // 출구 확인
        if (map[r][c] == 'x') {
            printf("\n미로 탐색 성공!\n");
            return 0;
        }

        // 방문한 곳 마킹 (벽이나 다시 방문하지 않게)
        map[r][c] = '.';

        // 상하좌우 인접 노드 탐색 및 스택에 push
        if (isValidLoc(r - 1, c)) locStack.push(Location2D(r - 1, c));
        if (isValidLoc(r + 1, c)) locStack.push(Location2D(r + 1, c));
        if (isValidLoc(r, c - 1)) locStack.push(Location2D(r, c - 1));
        if (isValidLoc(r, c + 1)) locStack.push(Location2D(r, c + 1));
    }

    printf("\n미로 탐색 실패!\n");
    return 0;
}