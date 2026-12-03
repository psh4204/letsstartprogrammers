/* 피로도 시스템
던전입장 최소 피로도와 던전탐험 후 소모 피로도가 있음.
- 예: 최소 80에 입장 후, 탐험 후에는 20이 소모됨

던전을 최대한 많이 탐험하려하는데,
유저의 피로도 k와 각 던전별 최소피로도, 소모피로도를 받아서
유저가 탐험할 수 있는 최대 던전수를 리턴하라.
- 던전 수: 1~ 8
- k: 1~ 5,000
- dungeons [][0]: 소모피로도 보다 항상 크거나 같음.
- dungeons [][1]: 소모피로도 1~1,000
- 던전들끼리는 파라미터가 같을 수 있음.

[풀이]
규칙 이런거 필요없이 경우의 수 싹다 봐야할것으로 보임.
*/

#include "bits/stdc++.h"
using namespace std;
vector<bool> g_visited(8,false);
int g_tripCnt = 0;
int g_maxCnt = 0;

void GoTrip(const vector<vector<int>> & dgs, int user)
{
    for(int dIdx = 0; dIdx < dgs.size(); dIdx++)
    {
        if(g_visited[dIdx] || dgs[dIdx][0] > user)
        {
            continue;
        }
        
        g_visited[dIdx] = true;
        g_tripCnt+=1;
        g_maxCnt = max(g_tripCnt, g_maxCnt);
        
        GoTrip(dgs,user-dgs[dIdx][1]);
        
        g_tripCnt-=1;
        g_visited[dIdx] = false;
    }
}

int solution(int k, vector<vector<int>> dungeons) {
    int answer = -1;
    GoTrip(dungeons,k);
    answer = g_maxCnt;
    return answer;
}