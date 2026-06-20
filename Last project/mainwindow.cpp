#include "MainWindow.h"

// =============================================================
// [MapOverlay 커스텀 위젯 구현부]
// 지도 위에 공항 노드와 운항 노선을 그리는 역할을 담당
// =============================================================

// MapOverlay 생성자: 부모 위젯과 데이터 참조(포인터)를 초기화
MapOverlay::MapOverlay(QWidget *parent, QMap<int, AirportNode>* airports, QMap<int, QVector<int>>* graph, int* selectedId)
    : QWidget(parent), m_airports(airports), m_graph(graph), m_selectedId(selectedId) 
{
    // 위젯의 배경을 투명하게 설정하여, 부모 위젯에 설정된 지도 이미지가 비치도록 함
    setAttribute(Qt::WA_TranslucentBackground);
}

// 위젯이 화면에 그려질 때 호출되는 이벤트 핸들러
void MapOverlay::paintEvent(QPaintEvent *event) {
    QPainter painter(this); // 그리기를 위한 QPainter 객체 생성
    painter.setRenderHint(QPainter::Antialiasing); // 선을 부드럽게 표현하기 위한 안티앨리어싱 설정

    // 원본 좌표계(2540x1300)와 현재 위젯 크기(1000x512) 간의 스케일 비율 계산
    double origW = 2540.0;
    double origH = 1300.0;
    double widgetW = 1000.0; 
    double widgetH = 512.0; 

    // 화면 비율에 맞춘 최적의 스케일 결정
    double scale = qMin(widgetW / origW, widgetH / origH);
    double actualW = origW * scale;
    double actualH = origH * scale;

    // 이미지가 중앙에 위치하도록 오프셋 좌표 계산
    double offsetX = (widgetW - actualW) / 2.0;
    double offsetY = (widgetH - actualH) / 2.0;

    // 공항의 원본 좌표를 실제 화면 좌표(픽셀)로 변환해주는 람다 함수
    auto getScreenPos = [&](int origX, int origY) -> QPointF {
        return QPointF(offsetX + (origX * scale), offsetY + (origY * scale));
    };

    // [그래프 시각화] 공항 간 운항 노선(엣지) 그리기
    QPen linePen(Qt::black, 1, Qt::SolidLine); 
    painter.setPen(linePen);
    for (auto it = m_graph->begin(); it != m_graph->end(); ++it) {
        int fromId = it.key(); // 출발 공항 ID
        if (!m_airports->contains(fromId)) continue; // 유효성 검사
        AirportNode fromNode = m_airports->value(fromId);
        QPointF p1 = getScreenPos(fromNode.x, fromNode.y); // 화면상의 출발점 계산

        // 인접한 목적지들을 순회하며 선을 그음
        for (int toId : it.value()) {
            if (!m_airports->contains(toId)) continue;
            AirportNode toNode = m_airports->value(toId);
            QPointF p2 = getScreenPos(toNode.x, toNode.y); // 화면상의 도착점 계산
            painter.drawLine(p1, p2); // 선 그리기
        }
    }

    // [노드 시각화] 모든 공항의 위치를 원과 이름으로 표시
    for (const auto &node : *m_airports) {
        QPointF pos = getScreenPos(node.x, node.y); // 공항 위치 계산

        // 선택된 공항은 주황색, 나머지는 파란색으로 원을 그림
        if (node.id == *m_selectedId) {
            painter.setBrush(QBrush(QColor(255, 153, 0))); 
        } else {
            painter.setBrush(QBrush(QColor(0, 153, 255))); 
        }
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(pos, 5, 5); // 공항 표시 원 (반지름 5)

        // 공항 이름이 표시될 배경 사각형 그리기
        painter.setPen(QPen(QColor(80, 85, 95), 1));
        painter.setBrush(QBrush(QColor(20, 24, 30, 220)));
        QRectF textRect(pos.x() - 28, pos.y() - 32, 56, 20); 
        painter.drawRect(textRect);

        // 공항 이름 텍스트 설정 및 출력
        painter.setPen(Qt::white);
        QFont font = painter.font();
        font.setPointSize(9);
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(textRect, Qt::AlignCenter, node.name);
    }
}

// 사용자가 마우스를 클릭했을 때 발생하는 이벤트 핸들러
void MapOverlay::mousePressEvent(QMouseEvent *event) {
    // paintEvent와 동일한 스케일링/오프셋 계산 로직 재사용
    double origW = 2540.0; double origH = 1300.0;
    double widgetW = 1000.0; double widgetH = 512.0; 
    
    double scale = qMin(widgetW / origW, widgetH / origH);
    double offsetX = (widgetW - origW * scale) / 2.0;
    double offsetY = (widgetH - origH * scale) / 2.0;

    // 등록된 모든 공항을 확인하여 클릭 위치와 가까운 공항 찾기
    for (const auto &node : *m_airports) {
        double screenX = offsetX + (node.x * scale);
        double screenY = offsetY + (node.y * scale);
        
        // 클릭한 곳과 공항 사이의 거리가 15픽셀 이내라면 클릭된 것으로 간주
        if (qAbs(event->x() - screenX) < 15 && qAbs(event->y() - screenY) < 15) {
            emit airportClicked(node.id); // 해당 공항의 ID를 시그널로 보냄
            break;
        }
    }
}


// =============================================================
// [MainWindow 메인 클래스 구현부]
// 전체 UI 관리 및 데이터 로직 제어를 담당
// =============================================================

// MainWindow 생성자: 데이터 초기화 후 화면을 배치함
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("항공권 조회 및 예매 - 자료구조 실습");
    resize(1550, 620); // 윈도우 크기 고정
    initData();        // 데이터 적재
    setupUI();         // UI 컴포넌트 생성
}

// 프로그램에서 사용할 모든 공항 데이터와 그래프 노선, 항공편 정보를 초기화
void MainWindow::initData() {
    // 공항 노드(공항 ID, 이름, 좌표) 정의
    airports[1] = {1, "ICN", 1120, 395}; 
    airports[2] = {2, "CJU", 1115, 415}; 
    airports[3] = {3, "GMP", 1110, 390}; 
    airports[4] = {4, "NRT", 1175, 400}; 
    airports[5] = {5, "HKG", 1035, 480}; 
    airports[6] = {6, "SIN", 995,  610}; 
    airports[7] = {7, "LHR", 240,  310}; 
    airports[8] = {8, "JFK", 2210, 385}; 
    airports[9] = {9, "LAX", 1970, 425};
    airports[10] = {10, "PUS", 1130, 410};

    // 그래프 인접 리스트(노선 연결 정보) 정의
    graphAdjacentList[1] = {3, 2, 4, 5, 7, 9};
    graphAdjacentList[2] = {1, 3, 5, 10};
    graphAdjacentList[3] = {1, 2};
    graphAdjacentList[4] = {1, 9};
    graphAdjacentList[5] = {1, 2, 6};
    graphAdjacentList[6] = {5};
    graphAdjacentList[7] = {1, 8};
    graphAdjacentList[8] = {7, 9};
    graphAdjacentList[9] = {1, 4, 8};
    graphAdjacentList[10] = {2};

    selectedAirportId = 2; // 기본적으로 제주공항(ID:2) 선택

    // 각 공항별 출발/도착 항공편 정보 세팅
    departureFlights[1] = { {"[KE901]", "대한항공", "ICN ➔ LHR (런던)", "₩1,250,000", "12시간 30분"}, {"[OZ361]", "아시아나항공", "ICN ➔ NRT (도쿄)", "₩320,000", "2시간 20분"}, {"[KE012]", "대한항공", "ICN ➔ LAX (LA)", "₩1,450,000", "11시간 10분"} };
    arrivalFlights[1] = { {"[KE902]", "대한항공", "LHR (런던) ➔ ICN", "₩1,180,000", "11시간 50분"}, {"[OZ362]", "아시아나항공", "NRT (도쿄) ➔ ICN", "₩310,000", "2시간 25분"}, {"[LJ501]", "진에어", "CJU (제주) ➔ ICN", "₩88,000", "1시간 10분"} };

    // 제주공항 관련 항공편 정보
    departureFlights[2] = { {"[LJ302]", "진에어", "CJU ➔ GMP (김포)", "₩85,000", "1시간 0분"}, {"[LJ502]", "진에어", "CJU ➔ PUS (부산)", "₩75,000", "0시간 50분"} };
    arrivalFlights[2] = { {"[LJ301]", "진에어", "CJU ➔ GMP (김포)", "₩80,000", "1시간 0분"}, {"[LJ501]", "진에어", "CJU ➔ PUS (부산)", "₩70,000", "0시간 50분"} };

    // 김포공항 관련 항공편
    departureFlights[3] = { {"[KE1231]", "대한항공", "GMP ➔ CJU (제주)", "₩90,000", "1시간 5분"} };
    arrivalFlights[3] = { {"[LJ302]", "진에어", "CJU (제주) ➔ GMP", "₩85,000", "1시간 0분"} };

    // 도쿄(NRT) 공항 항공편
    departureFlights[4] = { {"[JL091]", "일본항공", "NRT ➔ LAX (LA)", "₩980,000", "9시간 45분"} };
    arrivalFlights[4] = { {"[OZ361]", "아시아나항공", "ICN (인천) ➔ NRT", "₩320,000", "2시간 20분"} };

    // 홍콩(HKG) 공항 항공편
    departureFlights[5] = { {"[CX711]", "캐세이퍼시픽", "HKG ➔ SIN (싱가포르)", "₩340,000", "3시간 55분"} };
    arrivalFlights[5] = { {"[HX622]", "홍콩항공", "ICN (인천) ➔ HKG", "₩290,000", "3시간 40분"} };

    // 싱가포르(SIN) 공항 항공편
    departureFlights[6] = { {"[SQ608]", "싱가포르항공", "SIN ➔ HKG (홍콩)", "₩410,000", "4시간 0분"} };
    arrivalFlights[6] = { {"[CX711]", "캐세이퍼시픽", "HKG (홍콩) ➔ SIN", "₩340,000", "3시간 55분"} };

    // 런던(LHR) 공항 항공편
    departureFlights[7] = { {"[BA217]", "영국항공", "LHR ➔ JFK (뉴욕)", "₩890,000", "8시간 15분"} };
    arrivalFlights[7] = { {"[KE901]", "대한항공", "ICN (인천) ➔ LHR", "₩1,250,000", "12시간 30분"} };

    // 뉴욕(JFK) 공항 항공편
    departureFlights[8] = { {"[AA104]", "아메리칸항공", "JFK ➔ LHR (런던)", "₩820,000", "7시간 45분"} };
    arrivalFlights[8] = { {"[BA217]", "영국항공", "LHR (런던) ➔ JFK", "₩890,000", "8시간 15분"} };

    // LA(LAX) 공항 항공편
    departureFlights[9] = { {"[UA512]", "유나이티드항공", "LAX ➔ JFK (뉴욕)", "₩330,000", "5시간 30분"} };
    arrivalFlights[9] = { {"[KE012]", "대한항공", "ICN (인천) ➔ LAX", "₩1,450,000", "11시간 10분"} };
}

// 윈도우 UI 레이아웃과 구성요소(지도, 리스트 위젯) 배치
void MainWindow::setupUI() {
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    // 메인 레이아웃: 좌측(지도)과 우측(항공편 리스트) 배치
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setContentsMargins(15, 15, 15, 15);
    mainLayout->setSpacing(20);

    // [좌측 영역] 지도 및 오버레이
    QWidget *leftContainer = new QWidget();
    leftContainer->setFixedSize(1000, 512);

    mapLabel = new QLabel(leftContainer);
    mapLabel->setGeometry(0, 0, 1000, 512);
    mapLabel->setAlignment(Qt::AlignCenter); 

    // 지도 이미지 불러오기 및 스케일링 설정
    QPixmap pixmap("sample.jpg");
    if (!pixmap.isNull()) {
        mapLabel->setPixmap(pixmap.scaled(1000, 512, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }

    // 커스텀 위젯(MapOverlay) 생성
    mapOverlay = new MapOverlay(leftContainer, &airports, &graphAdjacentList, &selectedAirportId);
    mapOverlay->setGeometry(0, 0, 1000, 512);

    // 공항 클릭 이벤트 연결
    connect(mapOverlay, &MapOverlay::airportClicked, this, &MainWindow::onAirportClicked);
    mainLayout->addWidget(leftContainer, 0, Qt::AlignVCenter);

    // [우측 영역] 항공편 상세 정보 리스트
    QWidget *rightWidget = new QWidget();
    QVBoxLayout *rightLayout = new QVBoxLayout(rightWidget);
    rightLayout->setContentsMargins(5, 0, 5, 0);
    rightLayout->setSpacing(10);

    infoTitleLabel = new QLabel();
    rightLayout->addWidget(infoTitleLabel);

    // 출발 항공편 리스트 위젯 생성
    rightLayout->addWidget(new QLabel("<b style='color:#66bb6a; font-size:14px;'>➔ 출발 항공편</b>"));
    departureListWidget = new QListWidget();
    departureListWidget->setStyleSheet("background-color: #1e222b; color: #ffffff; border: 1px solid #2d323f; font-size: 13px; padding: 8px;");
    departureListWidget->setWordWrap(true);
    departureListWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    connect(departureListWidget, &QListWidget::itemClicked, this, &MainWindow::onFlightSelected);
    rightLayout->addWidget(departureListWidget);

    // 도착 항공편 리스트 위젯 생성
    rightLayout->addWidget(new QLabel("<b style='color:#42a5f5; font-size:14px;'>➔ 도착 항공편</b>"));
    arrivalListWidget = new QListWidget();
    arrivalListWidget->setStyleSheet("background-color: #1e222b; color: #ffffff; border: 1px solid #2d323f; font-size: 13px; padding: 8px;");
    arrivalListWidget->setWordWrap(true);
    arrivalListWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    connect(arrivalListWidget, &QListWidget::itemClicked, this, &MainWindow::onFlightSelected);
    rightLayout->addWidget(arrivalListWidget);

    mainLayout->addWidget(rightWidget, 1); 
    centralWidget->setStyleSheet("background-color: #161920; color: #ffffff; font-family: 'Malgun Gothic';");

    onAirportClicked(selectedAirportId); // 초기 선택된 공항의 정보 출력
}

// 지도에서 공항을 클릭했을 때 호출되는 함수
void MainWindow::onAirportClicked(int airportId) {
    if (!airports.contains(airportId)) return; // 존재하지 않는 ID면 종료

    selectedAirportId = airportId;
    AirportNode node = airports[airportId];
    
    // 헤더 타이틀 업데이트
    QString displayName = node.name;
    infoTitleLabel->setText(QString("<h1 style='color:#ff9900; margin:0; font-size:24px;'>%1</h1><p style='color:#b0b5bc; margin:4px 0 10px 0; font-size:13px;'>아래 항공권을 클릭하시면 예매가 진행됩니다.</p>").arg(displayName));

    // 리스트 초기화
    departureListWidget->clear();
    arrivalListWidget->clear();

    // 출발 항공편 데이터 리스트에 추가 (데이터가 있으면 추가)
    if (departureFlights.contains(airportId) && !departureFlights[airportId].isEmpty()) {
        for (const auto &flight : departureFlights[airportId]) {
            QString itemText = QString("%1 %2  |  %3  |  %4  |  %5").arg(flight.id).arg(flight.airline).arg(flight.route).arg(flight.price).arg(flight.duration);
            QListWidgetItem *item = new QListWidgetItem(itemText);
            // 각 아이템에 클릭 시 사용할 데이터(UserRole) 저장
            item->setData(Qt::UserRole, flight.id); item->setData(Qt::UserRole + 1, flight.airline);
            item->setData(Qt::UserRole + 2, flight.route); item->setData(Qt::UserRole + 3, flight.price);
            item->setData(Qt::UserRole + 4, flight.duration);
            departureListWidget->addItem(item);
        }
    } else { departureListWidget->addItem("운항중인 출발 항공편이 없습니다."); }

    // 도착 항공편 데이터 리스트에 추가
    if (arrivalFlights.contains(airportId) && !arrivalFlights[airportId].isEmpty()) {
        for (const auto &flight : arrivalFlights[airportId]) {
            QString itemText = QString("%1 %2  |  %3  |  %4  |  %5").arg(flight.id).arg(flight.airline).arg(flight.route).arg(flight.price).arg(flight.duration);
            QListWidgetItem *item = new QListWidgetItem(itemText);
            item->setData(Qt::UserRole, flight.id); item->setData(Qt::UserRole + 1, flight.airline);
            item->setData(Qt::UserRole + 2, flight.route); item->setData(Qt::UserRole + 3, flight.price);
            item->setData(Qt::UserRole + 4, flight.duration);
            arrivalListWidget->addItem(item);
        }
    } else { arrivalListWidget->addItem("운항중인 도착 항공편이 없습니다."); }

    mapOverlay->update(); // 지도를 다시 그려서 선택된 공항 강조
}

// 리스트에서 특정 항공편을 선택했을 때 상세 정보를 띄우는 함수
void MainWindow::onFlightSelected(QListWidgetItem *item) {
    if (!item || item->data(Qt::UserRole).toString().isEmpty()) return;

    // 아이템 데이터 추출
    QString id = item->data(Qt::UserRole).toString();
    QString airline = item->data(Qt::UserRole + 1).toString();
    QString route = item->data(Qt::UserRole + 2).toString();
    QString price = item->data(Qt::UserRole + 3).toString();
    QString duration = item->data(Qt::UserRole + 4).toString();

    // 예매 완료 메시지 구성
    QString message = QString("<b>예매가 완료되었습니다.</b><br><br>"
                              "항공편: %1 (%2)<br>"
                              "구간: %3<br>"
                              "가격: %4<br>"
                              "소요 시간: %5").arg(id).arg(airline).arg(route).arg(price).arg(duration);
                              
    // 메시지 박스 출력
    QMessageBox::information(this, "예매 완료", message, QMessageBox::Ok);
}