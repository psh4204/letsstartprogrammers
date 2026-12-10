/* 타겟넘버
문제에서 target number가 주어지면,
해당 target number를 n개의 음이아닌 정수들로 더하고 빼서 여러조합을 짜서 만들수가 있음.
numbers가 target을 구하는 경우의 수를 구하라.
- numbers 개수 2~20
- number 크기는 1~50
- target은 1 ~1000

(풀이)
DFS로 풀면 될듯
*/

#include "bits/stdc++.h"
using namespace std;
vector<int> g_calc = {+1, -1};
int g_cnt = 0;

void GetCombi(int nowIdx, int nowSum,const vector<int> & numbers,const int & target)
{
    if((int)nowIdx == (int)(numbers.size()-1))
    {
        if(nowSum == target)
        {
            g_cnt+=1;
        }
        return;
    }
    
    int nextIdx = nowIdx+1;
    for(int calcIdx = 0; calcIdx < 2; calcIdx++)
    {
        int nextSum = nowSum+ (numbers[nextIdx]* g_calc[calcIdx]);
        GetCombi(nextIdx, nextSum, numbers, target);
    }
}

int solution(vector<int> numbers, int target) {
    int answer = 0;
    GetCombi(-1,0,numbers, target);
    answer = g_cnt;
    return answer;
}