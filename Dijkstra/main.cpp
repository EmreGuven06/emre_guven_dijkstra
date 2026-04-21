#include <iostream>
#include <vector>
#include <queue>
#include <fstream>

using namespace std;

#define INF 1e9

void dijkstra(int start, int n, vector<vector<pair<int,int>>> &graph)
{
    vector<int> dist(n + 1, INF);

    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty())
    {
        int currentDist = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (currentDist > dist[u])
            continue;

        for (auto edge : graph[u])
        {
            int v = edge.first;
            int weight = edge.second;

            if (v > n) continue;

            if (dist[u] + weight < dist[v])
            {
                dist[v] = dist[u] + weight;
                pq.push({dist[v], v});
            }
        }
    }

    for (int i = 1; i <= n; i++)
    {
        cout << "Node " << i << " distance: " << dist[i] << endl;
    }
}

int main()
{
    ifstream file("USA-road-d.NY.gr");

    if (!file.is_open())
    {
        cout << "File is not opened" << endl;
        return 1;
    }

    string type;
    int n = 0, m = 0;

    
    while (file >> type)
    {
        if (type == "p")
        {
            string sp;
            file >> sp >> n >> m;
            break;
        }
        else
        {
            string skip;
            getline(file, skip);
        }
    }

    vector<vector<pair<int, int>>> graph(n + 1);

    int u, v, w;

    
    while (file >> type)
    {
        if (type == "a")
        {
            file >> u >> v >> w;

            if (u <= n && v <= n) // güvenlik
                graph[u].push_back({v, w});
        }
        else
        {
            string skip;
            getline(file, skip);
        }
    }

    file.close();

    dijkstra(1, n, graph);

    return 0;
}

