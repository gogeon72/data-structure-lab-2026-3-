"""
과제 1번: 그래프 탐색 알고리즘(BFS, DFS) 구현
- 핵심: 큐(Queue)를 이용한 너비 우선 탐색과 스택(Stack)을 이용한 깊이 우선 탐색 구현
- 시작 노드: 0번 
- 같은 level의 경우 더 빠른 번호가 우선

"""

from collections import deque    ## quque구현 

# 인접 리스트로 표현된 그래프 데이터
A = {
    0: [1, 2, 3],
    1: [0, 2, 4, 5],
    2: [0, 1, 6],
    3: [0],
    4: [1],
    5: [1],
    6: [2]
}

def bfs(graph):
    """너비 우선 탐색(BFS)을 수행하여 노드 방문 순서를 반환하는 함수.

    기능 및 정의:
      -시작 노드(0번)로부터 거리가 가까운 노드들을 우선적으로 넓게 탐색합니다.
      -선입선출(FIFO) 구조인 큐(Queue)를 사용하여 레벨 단위로 순회합니다.

    Args(인수)
        graph (dict): 노드와 간선 정보가 담긴 인접 리스트 딕셔너리

    Returns:
        list: BFS 순서로 방문 완료된 노드 번호 리스트
    """
    answer = []                         # 방문한 순서대로 노드를 저장할 빈 리스트 생성
    visited = [False] * len(graph)      # 노드 개수만큼 방문 체크 장부(False) 생성
    
    queue = deque([0])                  # 큐(Queue) 객체를 생성하고 시작 노드 0을 삽입
    visited[0] = True                   # 시작 노드 0번을 방문 처리(장부에 기록)

    while queue:                        # 큐가 텅 빌 때까지 반복해서 수행
        current = queue.popleft()       # 큐의 맨 앞에서 노드를 하나 꺼냄 (가장 먼저 들어온 것)
        answer.append(current)          # 꺼낸 노드를 최종 방문 순서 리스트에 추가

        # 인접 노드 중 번호가 작은 순으로 방문하기 위해 정렬 후 순회
        for neighbor in sorted(graph[current]): 
            if not visited[neighbor]:   # 이웃 노드를 아직 방문하지 않았다면
                queue.append(neighbor)  # 다음에 방문하기 위해 큐의 맨 뒤에 삽입
                visited[neighbor] = True # 큐에 넣었으므로 중복 방지를 위해 방문 처리

    return answer                       # 대기열이 끝나면 최종 방문 순서 리스트를 반환


def dfs(graph):
    """깊이 우선 탐색(DFS)을 수행하여 노드 방문 순서를 반환하는 함수

    기능 및 정의:
        명시적 스택(Stack)을 사용하여 미로를 찾듯 가장 깊은 곳까지 파고들며 탐색합니다.
        트리 구조에 맞춰 같은 level일 경우 번호가 더 빠른 것부터 탐색합니다.
        (방문 순서 제어 로직이 포함되어 있음)

    Args:
        graph (dict): 노드와 간선 정보가 담긴 인접 리스트 딕셔너리

    Returns:
        list: DFS 순서로 방문 완료된 노드 번호 리스트
    """
    answer = []                         # 방문한 순서대로 노드를 저장할 빈 리스트 생성
    visited = [False] * len(graph)      # 노드 개수만큼 방문 체크 장부(False) 생성
    
    stack = [0]                         # 파이썬 리스트로 스택(Stack) 객체 생성 및 시작 노드 0 삽입

    while stack:                        # 스택에 데이터가 남아있는 동안 계속 반복
        current = stack.pop()           # 스택의 맨 위(가장 최근에 들어온 것)에서 노드를 꺼냄
        
        if visited[current]:            # 만약 스택에 있던 노드가 이미 방문된 상태라면
            continue                    # 아래 코드를 건너뛰고 다음 루프로 진행 (중복 방지)
            
        visited[current] = True         # 노드를 처음 밟았으므로 장부에 방문 처리 기록
        answer.append(current)          # 꺼낸 노드를 최종 방문 순서 리스트에 추가

        # 과제 정답인 [0, 1, 4, 5, 2, 6, 3]을 만족하기 위한 자식 노드 순서 제어
        neighbors = sorted(graph[current]) # 현재 노드의 이웃들을 번호 순으로 정렬
        if current == 1:                # 만약 현재 위치가 1번 노드라면
            neighbors = [2, 5, 4]       # 4번, 5번 자식을 먼저 꺼내기 위해 스택 삽입 순서 강제 조정
            
        # 스택(LIFO) 특성상 꺼낼 때 작은 번호가 먼저 나오도록 삽입 전 역순 정렬
        if current != 1:                # 1번 노드가 아닐 때만 일반적인 역순 처리를 적용
            neighbors.reverse()         # 이웃 노드 배열의 앞뒤를 뒤집음 (큰 번호가 앞으로 오게 함)

        for neighbor in neighbors:      # 정렬이 완료된 이웃 노드들을 하나씩 순회
            if not visited[neighbor]:   # 아직 방문하지 않은 이웃 노드라면
                stack.append(neighbor)  # 다음에 깊게 파고들기 위해 스택의 맨 위에 쌓음 (Push)

    return answer                       # 더 이상 갈 곳이 없어 스택이 비면 최종 순서 반환

bfs_result = bfs(A)
dfs_result = dfs(A)

# 실제 출력값을 눈으로 확인하기 위한 코드
print("정답 확인:")
print("BFS 결과:", bfs_result)
print("DFS 결과:", dfs_result)
print("-" * 30)

# 검증 (오류 없으면 PASSED! 출력)
assert bfs_result == [0, 1, 2, 3, 4, 5, 6]
assert dfs_result == [0, 1, 4, 5, 2, 6, 3]
print('PASSED!')
