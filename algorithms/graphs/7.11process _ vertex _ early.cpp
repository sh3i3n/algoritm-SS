#include<iostream>
using namespace std;
void process_vertex_early(int v)
{
    cout << "Processed vertex" << v << endl;
}
void process_edge(int x, int y)
{
    cout << "Processed edge (" << x << "," << y << ")" << endl;
}