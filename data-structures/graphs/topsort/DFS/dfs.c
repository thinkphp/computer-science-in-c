#include <stdio.h>
#include <stdlib.h>

#define FIN "sortaret.in"
#define FOUT "sortaret.out"

typedef struct Node {
    int info;
    struct Node *next;
} Node;

typedef enum {
    ALB,
    GRI,
    NEGRU
} Culoare;

typedef struct {
    int nodes;
    Node **adj;
    Culoare *color;
} Graf;

/* Initializarea grafului */
void initGraf(Graf *g, int n) {
    g->nodes = n;

    g->adj = calloc(n + 1, sizeof(Node *));
    g->color = calloc(n + 1, sizeof(Culoare));
}

/* Adaugarea unei muchii orientate x -> y */
void addEdge(Graf *g, int x, int y) {
    Node *p = malloc(sizeof(Node));

    p->info = y;
    p->next = g->adj[x];
    g->adj[x] = p;
}

/* DFS cu trei culori */
int dfs(Graf *g, int node, int *ordine, int *k) {

    g->color[node] = GRI;

    Node *p = g->adj[node];

    while (p != NULL) {

        int vecin = p->info;

        if (g->color[vecin] == GRI) {
            return 0;  /* Ciclu detectat */
        }

        if (g->color[vecin] == ALB) {
            if (!dfs(g, vecin, ordine, k)) {
                return 0;
            }
        }

        p = p->next;
    }

    g->color[node] = NEGRU;

    ordine[(*k)--] = node;

    return 1;
}

/* Sortarea topologica */
int sortareTopologica(Graf *g, int *ordine) {

    int k = g->nodes;

    for (int i = 1; i <= g->nodes; i++) {

        if (g->color[i] == ALB) {

            if (!dfs(g, i, ordine, &k)) {
                return 0;
            }
        }
    }

    return 1;
}

/* Eliberarea memoriei */
void freeGraf(Graf *g) {

    for (int i = 1; i <= g->nodes; i++) {

        Node *p = g->adj[i];

        while (p != NULL) {
            Node *aux = p;
            p = p->next;
            free(aux);
        }
    }

    free(g->adj);
    free(g->color);
}

int main() {

    Graf g;
    int n, m, x, y;

    freopen(FIN, "r", stdin);
    freopen(FOUT, "w", stdout);

    scanf("%d %d", &n, &m);

    initGraf(&g, n);

    int *ordine = malloc((n + 1) * sizeof(int));

    for (int i = 0; i < m; i++) {
        scanf("%d %d", &x, &y);
        addEdge(&g, x, y);
    }

    if (sortareTopologica(&g, ordine)) {

        for (int i = 1; i <= n; i++) {
            printf("%d ", ordine[i]);
        }

    } else {
        printf("Graful contine un ciclu!\n");
    }

    free(ordine);
    freeGraf(&g);

    return 0;
}
