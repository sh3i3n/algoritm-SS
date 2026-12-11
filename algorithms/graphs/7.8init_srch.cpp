void initialize_search(graph * g)
{
srch_time = 0;
    for(int i = 0; i <=g->nvertices; i++)
    {
        processed[i] = 0;
        discovered[i] = 0;
        parent[i] = -1;
    }
}