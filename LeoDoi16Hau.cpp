#include <bits/stdc++.h>
using namespace std;
using namespace chrono;

const int N = 16;

int conflicts(vector<int> &board)
{
    int cnt = 0;
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++)
            if (board[i] == board[j] ||
                abs(board[i] - board[j]) == abs(i - j))
                cnt++;
    return cnt;
}

vector<int> hillClimbing()
{
    vector<int> board(N);
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(0, N - 1);

    for (int i = 0; i < N; i++)
        board[i] = dist(gen);

    while (true)
    {
        int currentConf = conflicts(board);
        if (currentConf == 0)
            return board;

        vector<int> best = board;
        int bestConf = currentConf;

        for (int row = 0; row < N; row++)
        {
            int original = board[row];

            for (int c = 0; c < N; c++)
            {
                if (c == original)
                    continue;

                board[row] = c;
                int newConf = conflicts(board);

                if (newConf < bestConf)
                {
                    bestConf = newConf;
                    best = board;
                }
            }

            board[row] = original;
        }

        if (bestConf >= currentConf)
            break;

        board = best;
    }

    return board;
}

int main()
{
    auto start = high_resolution_clock::now();

    vector<int> solution;
    while (true)
    {
        solution = hillClimbing();
        if (conflicts(solution) == 0)
            break;
    }

    auto end = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(end - start);

    cout << "Hill Climbing found solution.\n";
    cout << "Time: " << duration.count() << " ms\n";
}