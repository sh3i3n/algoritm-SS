#include"7.8init_srch.cpp"
#include"7.11process _ vertex _ early.cpp"
#include"7.10process_vertex_late.cpp"
#include<queue>
using namespace std;
void bfs(graph *g, int start)
{
    queue<int> q;
    int v;
    int y;
    edgenode * p;
    q.push(start);
    discovered[start] = 1;
    while(!q.empty())
    {
        v = q.front();
        q.pop();
        process_vertex_early(v);
        processed[v] = 1;
        p = g->edges[v];
        while(p != nullptr)
        {
            y = p->y;
            if(!processed[y] || g->directed)
            {
                process_edge(v, y)
            }
            if(!discovered[y])
            {
                q.push(y);
                discovered[y] = 1;
                parent[y] = v;
            }
            p = p->next;
        }
        process_vertex_late(v); 
    }
}
