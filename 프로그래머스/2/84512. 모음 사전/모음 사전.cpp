/*
'A', 'E', 'I', 'O', 'U' 조합으로 길이5이하 모든단어가 있는 단어장이 있음.
- A, AA, .... UUUUU 이렇게 있음.
단어가 하나 주어질때 해당 사전에서 몇번째 단어인지 return하라.

[풀이]
- 조합 만들어 보다가 알맞는값 나오면 카운트값 던지게끔 하자
*/

#include "bits/stdc++.h"
using namespace std;
vector<string> g_aeiou ={"A","E","I","O","U"};
set<string> g_words;

void CheckWord(string now)
{
    if(now.size() >= 5)
    {
        return;
    }
    for(int wIdx = 0; wIdx < g_aeiou.size(); wIdx++)
    {
        g_words.insert(now+g_aeiou[wIdx]);
        CheckWord(now+g_aeiou[wIdx]);
    }
}

int solution(string word) {
    int answer = 0;
    CheckWord("");
    for(auto w: g_words)
    {
        answer++;
        if(w == word)
        {
            break;
        }
    }
    return answer;
}