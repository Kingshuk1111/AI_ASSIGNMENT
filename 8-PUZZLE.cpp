
#include <iostream>
#include <queue>
#include <cmath>
using namespace std;

struct Node
{
    int a[3][3];
    int x, y, g, h;
};

int goal[3][3] = {
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 0}
};

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

int heuristic(int a[3][3])
{
    int h = 0;

    for(int i = 0; i < 3; i++)
        for(int j = 0; j < 3; j++)
        {
            int v = a[i][j];

            if(v != 0)
            {
                int r = (v - 1) / 3;
                int c = (v - 1) % 3;

                h += abs(i-r) + abs(j-c);
            }
        }

    return h;
}

struct Compare
{
    bool operator()(Node a, Node b)
    {
        return a.g + a.h > b.g + b.h;
    }
};

int main()
{
    Node start;

    cout << "Enter puzzle (0 for blank):\n";

    for(int i = 0; i < 3; i++)
        for(int j = 0; j < 3; j++)
        {
            cin >> start.a[i][j];

            if(start.a[i][j] == 0)
            {
                start.x = i;
                start.y = j;
            }
        }

    start.g = 0;
    start.h = heuristic(start.a);

    priority_queue<Node, vector<Node>, Compare> pq;

    pq.push(start);

    while(!pq.empty())
    {
        Node cur = pq.top();
        pq.pop();

        if(cur.h == 0)
        {
            cout << "\nGoal State Reached!\n";

            for(int i = 0; i < 3; i++)
            {
                for(int j = 0; j < 3; j++)
                    cout << cur.a[i][j] << " ";
                cout << endl;
            }

            return 0;
        }

        for(int k = 0; k < 4; k++)
        {
            int nx = cur.x + dx[k];
            int ny = cur.y + dy[k];

            if(nx >= 0 && nx < 3 && ny >= 0 && ny < 3)
            {
                Node next = cur;

                swap(next.a[cur.x][cur.y],
                     next.a[nx][ny]);

                next.x = nx;
                next.y = ny;

                next.g = cur.g + 1;
                next.h = heuristic(next.a);

                pq.push(next);
            }
        }
    }

    cout << "No solution found";

    return 0;
}
