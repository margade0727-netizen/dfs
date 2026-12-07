
#include "DS.h"

/*
  Графыг эхлүүлэх функц.
*/
void gr_init_graph(Graph *g, int n)
{
    int i;
    g->adj = (List *) malloc(sizeof(List) * (n + 1));
    g->n = n;
    g->m = 0;

    for (i = 0; i <= n; i++) {
        g->adj[i].head = g->adj[i].tail = NULL;
        g->adj[i].len = 0;
    }
}

// gr_connected_components() func-iig recursive-r ajilluulahiin tuld nemelteer function zohioh heregtei
//bolson tul end oruulchii. Ug ni uuruur hiih bsimu medkua...
static void dfs_visit(Graph *g, int *ccc, int i, int *visited)
{
    visited[i] = 1;
    (*ccc)++;
    Elm *current = g->adj[i].head;
    while (current != NULL) {
        int next = current->x;
        if (visited[next] == 0) {
            dfs_visit(g, ccc, next, visited);
        }
        current = current->next;
    }
}

/*
  Гүний хайлтаар холбоост бүрдлүүдийг олох функц.
*/
void gr_connected_components(Graph *g, int *cc)
{
    cc[0] = 0;

    /* Энд функцийг хэрэгжүүл */
    int i;
    int visited[g->n + 1];
    for(i = 1; i <= g->n; i++) {
      visited[i] = 0;
    }
    for(i=1; i<=g->n; i++){
      if(visited[i]==0){
        int ccc = 0;
        dfs_visit(g, &ccc, i, visited);
        cc[0]++;
        cc[cc[0]]= ccc;
      }
    }
}

/*
  Чиглэлгүй графт ирмэг нэмэх функц.
*/
void gr_add_edge(Graph *g, int x, int y)
{
    l_push_back(&g->adj[x], y); //x iin tugsguld y nemed
    l_push_back(&g->adj[y], x); //y iin tugsguld x nemed 
    // yr ni holbod ghiu
    g->m++; //tgd irmegee +1 hiine.
}