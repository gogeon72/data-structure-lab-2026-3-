#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMap>
#include <QVector>
#include <QString>
#include <QLabel>
#include <QListWidget>
#include <QMessageBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPainter>
#include <QMouseEvent>

// 공항의 기본 정보를 담는 구조체
struct AirportNode {
    int id;
    QString name;
    int x, y; // 지도 상의 좌표
};

// 항공편 정보를 담는 구조체
struct Flight {
    QString id;
    QString airline;
    QString route;
    QString price;
    QString duration;
};

// 지도 위에 공항과 노선을 그리는 커스텀 위젯
class MapOverlay : public QWidget {
    Q_OBJECT
public:
    MapOverlay(QWidget *parent, QMap<int, AirportNode>* airports, QMap<int, QVector<int>>* graph, int* selectedId);

signals:
    void airportClicked(int id); // 공항 클릭 시 발생하는 신호

protected:
    void paintEvent(QPaintEvent *event) override;     // 지도 및 노선 그리기
    void mousePressEvent(QMouseEvent *event) override; // 클릭 위치 감지

private:
    QMap<int, AirportNode>* m_airports;
    QMap<int, QVector<int>>* m_graph;
    int* m_selectedId;
};

// 메인 윈도우 클래스
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

private:
    void initData(); // 공항 및 노선 데이터 초기화
    void setupUI();  // 화면 구성 요소 배치
    void onAirportClicked(int airportId);      // 공항 클릭 시 항공편 목록 갱신
    void onFlightSelected(QListWidgetItem *item); // 항공편 클릭 시 예매창 출력

    QMap<int, AirportNode> airports;            // ID별 공항 정보
    QMap<int, QVector<int>> graphAdjacentList;  // 인접 리스트(그래프)
    QMap<int, QVector<Flight>> departureFlights; // 공항별 출발 항공편
    QMap<int, QVector<Flight>> arrivalFlights;   // 공항별 도착 항공편

    int selectedAirportId = -1; // 현재 선택된 공항 ID

    QLabel *mapLabel;
    MapOverlay *mapOverlay;
    QLabel *infoTitleLabel;
    QListWidget *departureListWidget;
    QListWidget *arrivalListWidget;
};

#endif // MAINWINDOW_H