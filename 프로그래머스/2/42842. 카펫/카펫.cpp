/* 카펫
노란색 칸을 중심으로 갈색칸들이 둘러지는 카펫이 있음.
갈색칸,노란색칸을 말해줄테니 이에 맞는 카펫의 가로,세로 길이를 리턴하라
- Brown : 8~5,000
- Yellow: 1~2,000,000
- 카펫길이는 가로가 세로보다 더 길거나 같음.
[풀이]
- 처음보는 유형인데
- 갈색카펫을 중심으로 가로는 늘리고, 세로는 줄여가면서 찾으면 될거같은데 생각해보니? 
- (brown -4) /2 -> 가로, 세로(1부터 시작) -> 곱해서 yellow에 맞는거 찾으면 가로 +2, 세로 +2 하면 답나올 듯

*/

#include <string>
#include <vector>

using namespace std;

vector<int> solution(int brown, int yellow) {
    vector<int> answer;
    int bMax = (brown -4)/2;
    for(int bY = 1; bY < bMax; bY++)
    {
        int bX = bMax - bY;
        if(yellow == (bY*bX))
        {
            answer.push_back(bX+2);
            answer.push_back(bY+2);
            break;
        }
    }
    
    return answer;
}