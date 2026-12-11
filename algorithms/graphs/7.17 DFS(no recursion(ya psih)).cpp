#include"7.1graph.cpp"
#include<stack>
#include<vector>
// Если передан trace, записываем +v при входе в вершину и -v при выходе.
void DFS(graph * g, int start, vector<int>* trace = nullptr)
{
    if(trace != nullptr)
        trace->clear();
    edgenode * edg;
    edgenode * nxt[MAXV+1]{};
    int st;
    bool mrk[MAXV+1]{};
    stack<int> stck;
    stck.push(start);
    bool dscvrd[MAXV+1]{};
    dscvrd[start] = 1;
    bool prcsd[MAXV+1]{};
    while(!stck.empty())
    {
        st = stck.top();
        if(mrk[st] == 0)
        {
            nxt[st] = g->edges[st];
            mrk[st] = 1;
            //преобработка
            if(trace != nullptr)
                trace->push_back(st);
        }
        edg = nxt[st];
        if(edg != nullptr)
        {
            //обработка
            nxt[st] = edg->next;
            if(!dscvrd[edg->y])
            {
                stck.push(edg->y);
                dscvrd[edg->y] = 1;
            }
        }
        else
        {
            //постобработка
            if(trace != nullptr)
                trace->push_back(-st);
            prcsd[st] = 1;
            stck.pop();
        }
    }
}
