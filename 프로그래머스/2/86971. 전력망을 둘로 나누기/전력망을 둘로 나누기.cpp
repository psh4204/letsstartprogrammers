/* 송전탑 둘로 나누기
송전탑은 트리형태로 이어져있는데, 전선을 하나 끊어서 전력네트워크를 두개로 쪼개려함. 
- 두 전력망의 송전탑개수의 최소값이 얼마인가? (절대값)
- 송전탑개수 n: 2~100
- 전선정보 wires: [v1,v2]: 엣지정보. v1,v2 (1~n)
- 무조건 트리형태로 주어짐.

[풀이]
- 인접리스트를 양방향으로 만들어둔다.
- 문제의 파라미터로 받아온 엣지정보를 기반으로 해당 엣지를 삭제한다는 전제하에, 노드순회를 둔다.
- visited는 인접행렬로 처리하자. (귀찮으니 그냥 매번 초기화 해주자)
- 방문한 노드의 개수는 unordered_set으로 쌓아서 처리하자.
   - 여기서 처리한 노드수로 최종 리턴 값을 구한다.
*/
#include <bits/stdc++.h>
using namespace std;
vector<vector<int>> g_adj(101);
vector<int> g_cnts;
int g_maxNode = 0;

void DFS(const int nowV,const int & rm1, const int & rm2, vector<vector<bool>> & vst, unordered_set<int> & vNodes)
{
    vNodes.insert(nowV);
    
    for(int xIdx = 0; xIdx < g_adj[nowV].size(); xIdx++)
    {
        int nextV = g_adj[nowV][xIdx];
        // 방문여부 확인
        if(vst[nowV][nextV] || vst[nextV][nowV])
        {
            continue;
        }
        // 라인삭제처리
        if((rm1 == nowV && rm2 == nextV)||(rm2 == nowV && rm1 == nextV))
        {
            continue;
        }
        vst[nowV][nextV] = true;
        vst[nextV][nowV] = true;
        DFS(nextV, rm1, rm2, vst, vNodes);
    }
}

int solution(int n, vector<vector<int>> wires) {
    int answer = 12345678;
    for(const auto & edgeInfo: wires)
    {
        g_adj[edgeInfo[0]].push_back(edgeInfo[1]);
        g_adj[edgeInfo[1]].push_back(edgeInfo[0]);
        g_maxNode = max(g_maxNode,edgeInfo[0]);
        g_maxNode = max(g_maxNode,edgeInfo[1]);
    }
    for(int wIdx= 0; wIdx < wires.size();wIdx++)
    {
        vector<vector<bool>> vst(101,vector<bool>(101,false)); // 방문노드확인용
        unordered_set<int> vNodes; // 방문노드카운트용
        //DFS (시작노드는 굳이 노드 두개다 볼필요가 없을것으로 판단되서 노드하나만 넣음)
        DFS(wires[wIdx][0],wires[wIdx][0], wires[wIdx][1], vst, vNodes);
        g_cnts.push_back(vNodes.size());
    }
    for(auto cnt: g_cnts)
    {
        answer = min(abs(n-cnt-cnt),answer);
    }
    return answer;
}