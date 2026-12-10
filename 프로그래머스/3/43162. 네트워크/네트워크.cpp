/* 네트워크
연결된 네트워크 그룹 개수를 구하라

컴퓨터개수: n (1~200)
computers: 인접행렬 (양방향)

(풀이)
- BFS로 visited 처리해가면서 처리하면 됨
*/
#include "bits/stdc++.h"
using namespace std;
typedef struct {
    int src;
    int dest;
}Node_t;

vector<vector<bool>> g_visited(200,vector<bool>(200,false));

int solution(int n, vector<vector<int>> computers) {
    int answer = 0;
    for(int y = 0; y < computers.size(); y++)
    {
        for(int x = 0; x < computers[y].size(); x++)
        {
            if(g_visited[y][x] == true)
            {
                continue;
            }
            if(computers[y][x] == 0)
            {
                continue;
            }
            answer+=1;
            queue<Node_t> Q;
            Q.push({y,x});
            while(Q.empty() == false)
            {
                Node_t now = Q.front();
                Q.pop();
                g_visited[now.src][now.dest] = true;
                g_visited[now.dest][now.src] = true;
                for(int nextSrc = 0; nextSrc < computers[now.dest].size(); nextSrc++)
                {
                    if(g_visited[now.dest][nextSrc] == true)
                    {
                        continue;
                    }
                    if(computers[now.dest][nextSrc] == 0)
                    {
                        continue;
                    }
                    Q.push({now.dest,nextSrc});
                }
            }
        }
    }
    return answer;
}