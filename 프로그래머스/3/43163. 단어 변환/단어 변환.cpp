/* 단어변환
begin, target단어의 집합 words가 있음. 최단구간을 찾아야함
- 한번에 한 알파벳만 변환가능
- words에 있는 단어로만 변환가능
- 모든단어는 동일한 길이: 3~10
- words는 중복없음. 갯수는 3~50
    - 그럼 target, begin이 words 에 들어가 있을수도 있다는 소리네
- begin과 target은 같지않음
- 변환불가하면 0 return.

예시
- b: hit. t: cog. words: hot,dot,dog,log,cog
- hit -> hot -> dot -> dog -> cog ... 4 (...??)
- 어렵다..

(풀이)
어케풀라는거지..?? 예시도 이해가안감
- 단어집에 있는 단어로만 이동이 가능한데 알파벳하나만 변경되어야함(hit -> hot -> dog -> cog)
- 풀라면 BFS로 풀어야할것으로 보이는데 음.
- 무지성 BFS 때리면 될지도

코드
- visited V, cnt, 합쳐진 word로 된 구조체에 BFS용 Queue에 넣어 관리
- V는 비트연산으로 관리하자
- 단어 하나하나 비교해서 한 단어만 바뀌는지만 체크해서 바로 queue에 넣는방식으로 가자
- 시작은 begin 에 V는 0, cnt 0 해서 queue넣고 진행
*/
#include "bits/stdc++.h"
using namespace std;
typedef struct{
    unsigned long long V;
    int cnt;
    string word;
}WORD_t;// Summed word type

// 단어 중 알파벳 하나만 차이나는지 확인
bool IsValidWord(string a, string b)
{
    int diff = 0;
    for(int wIdx = 0; wIdx < a.size(); wIdx++)
    {
        if(a[wIdx] != b[wIdx])
        {
            diff++;
        }
        if(diff > 1)
        {
            return false;
        }
    }
    return true;
}

// V 가능 여부 확인
bool IsVisited(unsigned long long visited, int vIdx)
{
    if(visited & (1ULL << vIdx))
    {
        return true;
    }
    return false;
}

// V 처리
unsigned long long CheckVisited(unsigned long long visited, int vIdx)
{
    return visited | (1ULL <<vIdx);
}

int solution(string begin, string target, vector<string> words) {
    int answer = 0;
    
    queue<WORD_t> Q;
    WORD_t b = {0ULL, 0, begin};
    Q.push(b);
    
    while(Q.empty() != true)
    {
        WORD_t now = Q.front();
        Q.pop();
        for(int wIdx = 0; wIdx < words.size(); wIdx++)
        {
            if(IsVisited(now.V, wIdx))
            {
                continue;
            }
            if(IsValidWord(now.word, words[wIdx]) == false)
            {
                continue;
            }
            WORD_t next = {CheckVisited(now.V,wIdx), now.cnt+1, words[wIdx]};
            
            if(next.word == target)
            {
                return next.cnt;
            }
            Q.push(next);
        }
    }
    
    return 0;
}