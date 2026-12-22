#include <fstream>
#include <vector>
#include <queue>
using namespace std;

ifstream fin("sortaret.in");
ofstream fout("sortaret.out");

int n, m;
vector<int> lista[50001];   // lista[x] = nodurile y pentru care exista muchia x -> y
int grad[50001];            // grad[y] = cate muchii intra in y

int main()
{
    fin >> n >> m;

    for (int i = 1; i <= m; i++)
    {
        int x, y;
        fin >> x >> y;
        lista[x].push_back(y);
        grad[y]++;
    }

    queue<int> coada;

    for (int i = 1; i <= n; i++)
        if (grad[i] == 0)
            coada.push(i);

    while (!coada.empty())
    {
        int nod = coada.front();
        coada.pop();

        fout << nod << " ";

        for (int i = 0; i < lista[nod].size(); i++)
        {
            int vecin = lista[nod][i];
            grad[vecin]--;
            if (grad[vecin] == 0)
                coada.push(vecin);
        }
    }

    return 0;
}
