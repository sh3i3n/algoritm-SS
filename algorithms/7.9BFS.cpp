#include"/home/otec/algoritm-SS/algorithms/7.1graph.cpp"
bool processed[MAXV + 1]; //обработанные вершины
bool discovered[MAXV + 1]; //ообнаруженные вершины
int parent[MAXV + 1];
int srch_time;
#include"7.8init_srch.cpp"
#include"7.11process _ vertex _ early.cpp"
#include"7.10process_vertex_late.cpp"
#include<queue>
using namespace std;
void bfs(graph *g, int start)
{
    queue<int> q; //очередь вершин, которые необходимо разобрать 
    int v; //текущая вершина
    int y; //сосед текущей вершины
    edgenode * p; //указатель на ребро
    q.push(start); //помещаем в начало очереди 
    discovered[start] = 1; //пищем, что вершина обнаруженна
    while(!q.empty()) //пока очередь не пуста, мы идём по вершинам и обрабатываем их, добавляя их соседей в очередь
    {
        v = q.front(); //достаём верхнюю вершину
        q.pop(); //удаляем достанный элемент из очереди
        process_vertex_early(v); //ранняя обработка вершины
        processed[v] = 1; //вершину обработали
        p = g->edges[v]; //получаем рёбра вышеобработанной вершины
        while(p != nullptr) //пока рёбра не закончаться, идём по ним и записываем не посещённые 
        {
            y = p->y; //идём в следующую вершину
            if(!processed[y] || g->directed) //если вершина ещё не посещена или граф не ориентированный
            {
                process_edge(v, y); //обрабатываем вершины
            }
            if(!discovered[y])
            {
                q.push(y); //записываем вершину в очередь 
                discovered[y] = 1; //пишем, что она посещена
                parent[y] = v;
            }
            p = p->next; //смотрим на следующее ребро v
        }
        process_vertex_late(v);  //постобработка v
    }
}
