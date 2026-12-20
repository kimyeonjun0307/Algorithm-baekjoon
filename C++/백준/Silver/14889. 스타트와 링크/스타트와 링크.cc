#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <vector>

using Matrix = std::vector<std::vector<int>>;

int CalcDiff(const Matrix& s, const std::vector<bool>& isStart)
{
    const int n = static_cast<int>(s.size());
    int start = 0;
    int link = 0;
    for (int i = 0; i < n; ++i)
    {
        for (int j = i + 1; j < n; ++j)
        {
            const int pair = s[i][j] + s[j][i];
            if (isStart[i] && isStart[j])        start += pair;
            else if (!isStart[i] && !isStart[j]) link += pair;
        }
    }
    return std::abs(start - link);
}

void Dfs(const Matrix& s, std::vector<bool>& isStart,
         int next, int picked, int& best)
{
    const int n = static_cast<int>(s.size());
    if (picked == n / 2)
    {
        best = std::min(best, CalcDiff(s, isStart));
        return;
    }
    for (int i = next; i < n; ++i)
    {
        isStart[i] = true;                    // 선택
        Dfs(s, isStart, i + 1, picked + 1, best);
        isStart[i] = false;                   // 되돌리기
        if (best == 0) return;                // 더 줄일 수 없음
    }
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    std::cin >> n;
    Matrix s(n, std::vector<int>(n));
    for (auto& row : s)
        for (int& v : row)
            std::cin >> v;

    std::vector<bool> isStart(n, false);
    isStart[0] = true;                        // 0번은 스타트 팀에 고정
    int best = std::numeric_limits<int>::max();
    Dfs(s, isStart, 1, 1, best);

    std::cout << best << '\n';
    return 0;
}