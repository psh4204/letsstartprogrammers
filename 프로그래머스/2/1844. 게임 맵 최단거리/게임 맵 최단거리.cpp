/* 게임맵 최단거리
내케릭이 상대진영에 최대한 빨리도착하는게 좋음. (BFS)
- 최대한빨리도착했을때 걸리는 카운트를 리턴하라
- 만약 도착을 못하는 맵이라면 -1을 리턴하라
- maps는 n m 으로되어있으며 1~100 임
- maps는 0과 1로 이루어져있으며, 1이 길임
- 케릭터의 시작위치는 최상단 좌측인 1,1 에 있음.
- 상대진영은 최하단 우측인 n,m으로 주어짐

(풀이)
- BFS로 풀면됨
*/

#include "bits/stdc++.h"
using namespace std;
typedef struct{
    int y;
    int x;
}Road_t;
vector<int> g_y = {0,1,0,-1};
vector<int> g_x = {-1,0,1,0};

int solution(vector<vector<int> > maps)
{
    int answer = 0;
    bool isReached = false;
    Road_t target = {(int)(maps.size()-1), (int)(maps[0].size()-1)};
    vector<vector<int>> V(target.y+1, vector<int>(target.x+1,-1));
    queue<Road_t> Q;
    
    V[0][0] = 1;
    Q.push({0,0});
    while(Q.empty() == false && isReached == false)
    {
        Road_t now = Q.front();
        Q.pop();
        for(int rIdx = 0; rIdx < 4; rIdx++)
        {
            Road_t next = {now.y+g_y[rIdx], now.x+g_x[rIdx]};
            if(next.y > target.y || next.x > target.x || next.y <0 || next.x <0)
            {
                continue;
            }
            if(maps[next.y][next.x] == 0)
            {
                continue;
            }
            if(V[next.y][next.x] != -1)
            {
                continue;
            }
            V[next.y][next.x] = V[now.y][now.x]+1;
            if(target.y == next.y && target.x == next.x)
            {
                isReached = true;
                break;
            }
            Q.push({next.y,next.x});
        }
    }
    answer = V[target.y][target.x];
    return answer;
}