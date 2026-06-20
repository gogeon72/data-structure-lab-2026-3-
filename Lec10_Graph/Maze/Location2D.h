#ifndef LOCATION2D_H
#define LOCATION2D_H

struct Location2D {
    int row;
    int col;
    // 생성자: 좌표를 초기화
    Location2D(int r = 0, int c = 0) : row(r), col(c) {}

    // 좌표 비교를 위한 연산자 오버로딩 (필요 시 사용)
    bool operator==(const Location2D& other) const {
        return row == other.row && col == other.col;
    }
};

#endif