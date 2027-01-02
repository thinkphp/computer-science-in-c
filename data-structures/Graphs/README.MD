
# Grafuri: teorie, reprezentări și parcurgeri

1. [De ce grafuri?](#1-de-ce-grafuri)
2. [Definiții de bază](#2-definiții-de-bază)
3. [Tipuri de grafuri](#3-tipuri-de-grafuri)
4. [Terminologie](#4-terminologie)
5. [Reprezentarea grafurilor](#5-reprezentarea-grafurilor)
6. [Comparație între reprezentări](#6-comparație-între-reprezentări)
7. [Parcurgerea în adâncime (DFS)](#7-parcurgerea-în-adâncime-dfs)
8. [Parcurgerea în lățime (BFS)](#8-parcurgerea-în-lățime-bfs)
9. [DFS versus BFS](#9-dfs-versus-bfs)
10. [Aplicații ale parcurgerilor](#10-aplicații-ale-parcurgerilor)
11. [Fișierele din proiect](#11-fișierele-din-proiect)

---

## 1. De ce grafuri?

Un **graf** este un mod abstract de a reprezenta **conectivitatea**, folosind **noduri** (numite și **vârfuri**) și **muchii**:

- nodurile se etichetează de obicei de la 1 la `n` (în implementările în C din acest document le numerotăm de la 0 la `n-1`, pentru că indicii tablourilor pornesc de la 0);
- cele `m` muchii leagă anumite perechi de noduri;
- muchiile pot fi **orientate** (într-un singur sens) sau **neorientate** (în ambele sensuri);
- nodurile și muchiile pot avea asociate **informații auxiliare** (nume, cost, distanță, valoare).

În multe aplicații trebuie memorate informații despre **conectivitate** sau despre **relații între perechi de obiecte**:

- rețele sociale (persoane și prietenii dintre ele);
- rețele de drumuri (intersecții și străzi);
- rețele de calculatoare (calculatoare și conexiunile dintre ele);
- jocuri pe calculator, circuite electrice, hărți, pagini web și hiperlegăturile lor.

Uneori ne interesează să găsim **cea mai scurtă cale** între două structuri (de exemplu, un pachet de date ar trebui să treacă prin cât mai puține conexiuni intermediare). Alteori ne interesează doar dacă **există o cale** între ele. Graful este modelul care permite tratarea eficientă a acestor probleme.

### Probleme clasice formulate cu grafuri

Foarte multe probleme se formulează și se rezolvă în termeni de grafuri:

- **drumuri minime** (*shortest path*): cea mai scurtă cale între noduri;
- **fluxuri în rețele** (*network flow*): câtă informație, apă sau trafic poate trece printr-o rețea;
- **cuplaje** (*matching*): asocierea optimă a perechilor, de exemplu angajați și sarcini;
- **problema 2-SAT**: satisfiabilitatea formulelor logice cu câte două literale pe clauză;
- **colorarea grafurilor** (*graph coloring*): colorarea nodurilor astfel încât nodurile adiacente să aibă culori diferite;
- **problema comis-voiajorului** (*Traveling Salesman Problem*, TSP): cel mai scurt traseu care vizitează toate nodurile o singură dată. Nu se cunoaște niciun algoritm eficient (polinomial) pentru ea, iar întrebarea dacă există unul face parte din problema deschisă **P versus NP**;
- și multe altele.

---

## 2. Definiții de bază

Un **graf** `G = (V, E)` este format din:

- o mulțime `V` de **noduri** (sau **vârfuri**, în engleză *vertices*);
- o mulțime `E` de **muchii** sau **arce** (în engleză *edges*), care leagă perechi de noduri.

Notații folosite în continuare:

- `n = |V|` este numărul de noduri;
- `m = |E|` este numărul de muchii (sau arce).

### Graf neorientat

Muchia este o pereche **neordonată** `{x, y}`, adică `{x, y} = {y, x}`. Legătura merge în ambele sensuri.

### Graf orientat (digraf)

Arcul este o pereche **ordonată** `(x, y)`, cu `(x, y) ≠ (y, x)`. Legătura merge doar de la `x` la `y`:

- `x` este **baza** (originea) arcului;
- `y` este **vârful** (destinația) arcului;
- se spune că `y` este **adiacent** lui `x`;
- arcul `(x, y)` **iese** din `x` și **intră** în `y`.

### Graf ponderat (etichetat)

Fiecărei muchii (sau fiecărui nod) i se asociază o **etichetă**: un cost, o distanță, o valoare. De exemplu, într-o rețea de drumuri, ponderea unei muchii poate fi lungimea drumului.

---

## 3. Tipuri de grafuri

| Tip | Descriere |
|---|---|
| Neorientat | Muchiile nu au sens. |
| Orientat | Arcele au sens, de la bază la vârf. |
| Ponderat | Muchiile (arcele) au asociat un cost. |
| Complet | Orice pereche de noduri distincte este legată printr-o muchie. Are `n(n-1)/2` muchii (neorientat). |
| Conex | Între oricare două noduri există o cale (graf neorientat). |
| Tare conex | Pentru oricare noduri `v`, `w` există o cale de la `v` la `w` **și** una de la `w` la `v` (graf orientat). |
| Aciclic | Nu conține cicluri. |
| Arbore | Graf neorientat conex și aciclic. Are exact `n - 1` muchii. |
| Bipartit | Nodurile se pot împărți în două mulțimi, astfel încât orice muchie leagă un nod dintr-o mulțime de unul din cealaltă. |

---

## 4. Terminologie

**Adiacență și incidență.** Două noduri unite printr-o muchie sunt **adiacente**. Muchia este **incidentă** cu fiecare dintre cele două noduri ale sale.

**Gradul unui nod** `deg(v)` (graf neorientat) este numărul de muchii incidente cu `v`.

- Suma gradelor tuturor nodurilor este `2m` (fiecare muchie este numărată de două ori).
- În graful orientat se deosebesc **gradul exterior** (numărul de arce care ies din nod) și **gradul interior** (numărul de arce care intră în nod).

**Cale (drum).** O succesiune de noduri `v1, v2, ..., vk`, astfel încât există muchiile (arcele) `(v1, v2), (v2, v3), ..., (v(k-1), vk)`.

- **Lungimea** căii este numărul de muchii (arce) din ea.
- Prin convenție, calea de la un nod la el însuși are lungimea 0.
- O cale este **simplă** dacă toate nodurile ei sunt distincte (cu excepția, eventual, a primului și ultimului).

**Ciclu.** O cale care pornește și se termină în același nod.

**Subgraf.** Un graf `G' = (V', E')` este subgraf al lui `G = (V, E)` dacă `V' ⊆ V` și `E' ⊆ E`. Subgraful **indus** de `V'` păstrează toate muchiile lui `G` care au ambele capete în `V'`.

**Componentă conexă.** Un subgraf conex maximal al unui graf neorientat. Un graf neorientat este conex dacă are o singură componentă conexă.

**Componentă tare conexă.** Un subgraf maximal tare conex al unui graf orientat.

**Graf rar și graf dens.** Un graf cu `m` mult mai mic decât `n²` este **rar**. Un graf cu `m` apropiat de `n²` este **dens**.

### Exemplu: graf neorientat cu două componente conexe

```
 2 --- 0 --- 1        4 --- 5 --- 6
       \     /
        \   /
         \ /
          3
```

Varianta din fișierul `graf_2comp.in` (7 noduri, 6 muchii):

```
Noduri: {0, 1, 2, 3, 4, 5, 6}
Muchii: {0,1} {0,2} {0,3} {1,3} {4,5} {6,5}
Componente conexe: {0, 1, 2, 3} și {4, 5, 6}
```

---

## 5. Reprezentarea grafurilor

Există două structuri de date folosite în mod obișnuit: **matricea de adiacență** și **listele de adiacență**. Ambele se folosesc atât pentru grafuri orientate, cât și pentru cele neorientate.

În exemplele din acest document nodurile sunt numerotate de la **0 la n-1**, pentru că în limbajul C indicii tablourilor pornesc de la 0.

### Graful de exemplu

Graf orientat cu 5 noduri și 8 arce (fișierul `graf.in`):

```
Arce: 0→1, 0→2, 1→2, 1→3, 1→4, 2→3, 3→4, 4→0
```

Fișierul de intrare are formatul `n m`, urmat de `m` perechi `x y`:

```
5 8
0 1
0 2
1 2
1 3
1 4
2 3
3 4
4 0
```

### 5.1 Matricea de adiacență

Matricea de adiacență `A` este o matrice `n × n`:

```
A[i][j] = 1, dacă (i, j) ∈ E
A[i][j] = 0, dacă (i, j) ∉ E
```

Pentru graful de exemplu:

```
     0  1  2  3  4
0    0  1  1  0  0
1    0  0  1  1  1
2    0  0  0  1  0
3    0  0  0  0  1
4    1  0  0  0  0
```

**Proprietăți:**

- Pentru un graf **neorientat**, matricea este **simetrică**: `A[i][j] = A[j][i]`.
- Pentru un graf **orientat**, matricea este în general nesimetrică.
- Pentru un graf **ponderat**, în loc de 1 se memorează ponderea arcului, iar pentru lipsa arcului se folosește o valoare specială (de exemplu 0 sau infinit). Matricea se numește atunci **matricea costurilor**.
- Dacă muchiile au mai multe informații asociate, în matrice se pot păstra pointeri către structuri alocate dinamic (sau `NULL` când muchia lipsește).

**Avantaj:** verificarea existenței unei muchii se face în timp constant, `O(1)`.

**Dezavantaj:** spațiul este `O(n²)` indiferent de numărul de muchii, iar obținerea vecinilor unui nod costă `O(n)`.

**Structura în C:**

```c
typedef struct {
    int n;          /* numărul de noduri */
    int **m;        /* matricea de adiacență */
} Graf;
```

**Construirea din fișier:**

```c
Graf citire(void) {
    Graf g;
    int nr_muchii;

    FILE *f = fopen("graf.in", "r");
    if (f == NULL) {
        printf("Nu pot deschide graf.in\n");
        exit(1);
    }
    fscanf(f, "%d %d", &g.n, &nr_muchii);

    g.m = (int **)malloc(g.n * sizeof(int *));
    for (int i = 0; i < g.n; i++)
        g.m[i] = (int *)calloc(g.n, sizeof(int));   /* calloc: totul pornește cu 0 */

    for (int i = 0; i < nr_muchii; i++) {
        int x, y;
        fscanf(f, "%d %d", &x, &y);
        g.m[x][y] = 1;
        if (!ORIENTAT)          /* graf neorientat: matrice simetrică */
            g.m[y][x] = 1;
    }
    fclose(f);
    return g;
}
```

**Eliberarea memoriei** (mai întâi liniile, apoi vectorul de pointeri):

```c
void elibereaza(Graf g) {
    for (int i = 0; i < g.n; i++)
        free(g.m[i]);
    free(g.m);
}
```

### 5.2 Listele de adiacență

Pentru fiecare nod `v` se memorează **lista vecinilor** lui, adică a nodurilor `w` pentru care `(v, w) ∈ E`. Întregul graf este un tablou indexat după noduri, în care intrarea `i` conține lista nodurilor adiacente cu `i`.

Pentru graful de exemplu:

```
0: 1 → 2
1: 2 → 3 → 4
2: 3
3: 4
4: 0
```

**Avantaj:** spațiul este `O(n + m)`, deci este potrivită pentru grafuri rare. Obținerea vecinilor lui `v` costă `O(grad(v))`.

**Dezavantaj:** verificarea existenței unei muchii `(x, y)` costă `O(grad(x))`, pentru că trebuie căutat `y` în lista lui `x`.

Listele pot fi implementate în două moduri.

#### Liste dinamice (liste simplu înlănțuite)

Fiecare listă este o listă simplu înlănțuită, cu noduri alocate dinamic. Intrarea `lista[i]` conține adresa primului element din lista nodului `i`.

```c
typedef struct Nod {
    int info;               /* vecinul */
    struct Nod *urm;        /* următorul vecin din listă */
} Nod;

Nod *lista[MAX];            /* lista[i] = capul listei vecinilor lui i */
```

Inserare **ordonată crescător**, astfel încât vecinii să fie vizitați în aceeași ordine ca la matrice:

```c
void adauga_in_lista(int x, int y) {
    Nod *nou = (Nod *)malloc(sizeof(Nod));
    nou->info = y;
    if (lista[x] == NULL || y < lista[x]->info) {
        nou->urm = lista[x];
        lista[x] = nou;
    } else {
        Nod *p = lista[x];
        while (p->urm != NULL && p->urm->info < y)
            p = p->urm;
        nou->urm = p->urm;
        p->urm = nou;
    }
}
```

La graf neorientat, pentru fiecare muchie `{x, y}` se apelează `adauga_in_lista(x, y)` și `adauga_in_lista(y, x)`.

**Eliberarea memoriei:**

```c
void elibereaza_liste(int n) {
    for (int i = 0; i < n; i++) {
        Nod *p = lista[i];
        while (p != NULL) {
            Nod *aux = p;
            p = p->urm;
            free(aux);
        }
        lista[i] = NULL;
    }
}
```

#### Liste statice (două tablouri)

Se folosesc două tablouri:

- `vecini[]` conține, una după alta, listele de vecini ale tuturor nodurilor; **fiecare listă se încheie cu valoarea `-1`**;
- `start[]` are dimensiunea `n`, iar `start[i]` este indicele din `vecini[]` de unde începe lista nodului `i`.

Pentru graful de exemplu:

```
start  = [0, 3, 7, 9, 11]
vecini = [1, 2, -1,  2, 3, 4, -1,  3, -1,  4, -1,  0, -1]
          └ nod 0 ┘  └─ nod 1 ──┘  └ 2 ┘  └ 3 ┘  └ 4 ┘
```

```c
typedef struct {
    int n;
    int *start;     /* start[i] = unde începe lista lui i în vecini[] */
    int *vecini;    /* listele de vecini, fiecare terminată cu -1 */
} GrafStatic;
```

Parcurgerea vecinilor nodului `v`:

```c
for (int i = g.start[v]; g.vecini[i] != -1; i++) {
    int w = g.vecini[i];
    /* ... prelucrează vecinul w ... */
}
```

Construirea se face în două etape: se calculează gradul fiecărui nod (pentru a ști cât spațiu ocupă fiecare listă, `grad + 1` poziții), apoi se completează tablourile.

---

## 6. Comparație între reprezentări

| | Matrice de adiacență | Liste de adiacență |
|---|---|---|
| Memorie | O(n²) | O(n + m) |
| Există muchia (x, y)? | O(1) | O(grad(x)) |
| Parcurgerea vecinilor lui x | O(n) | O(grad(x)) |
| DFS / BFS complet | O(n²) | O(n + m) |
| Potrivită pentru | grafuri dense | grafuri rare |

**Cum alegi:**

- dacă graful este **rar** (puține muchii față de `n²`), listele economisesc memorie și fac parcurgerile mai rapide;
- dacă graful este **dens**, sau dacă testezi des existența unei muchii, matricea este mai simplă și mai rapidă la verificare;
- pentru `n` foarte mare, matricea devine impracticabilă (de exemplu, pentru `n = 100 000` ar avea `10^10` elemente).

---

## 7. Parcurgerea în adâncime (DFS)

**DFS** (*Depth-First Search*) pornește dintr-un nod, îl marchează ca vizitat, apoi merge **recursiv** în primul vecin nevizitat. Când un nod nu mai are vecini nevizitați, parcurgerea **se întoarce** (*backtracking*) la nodul anterior și încearcă următorul vecin.

Un vector `viz[]` (vizitat) împiedică reluarea nodurilor și, implicit, buclele infinite pe cicluri.

### Pseudocod

```
DFS(v):
    viz[v] = 1
    prelucrează v
    pentru fiecare vecin w al lui v:
        dacă viz[w] == 0:
            DFS(w)
```

### Implementare cu matrice de adiacență

```c
void dfs_matrice(Graf g, int v, int viz[]) {
    viz[v] = 1;
    printf("%d ", v);
    for (int w = 0; w < g.n; w++)
        if (g.m[v][w] == 1 && !viz[w])
            dfs_matrice(g, w, viz);
}
```

### Implementare cu liste de adiacență

```c
void dfs_liste(int v, int viz[]) {
    viz[v] = 1;
    printf("%d ", v);
    for (Nod *p = lista[v]; p != NULL; p = p->urm)
        if (!viz[p->info])
            dfs_liste(p->info, viz);
}
```

### Apelul

```c
int viz[MAX] = {0};     /* inițial niciun nod nu este vizitat */
dfs_matrice(g, start, viz);
```

### Complexitate

- cu matrice de adiacență: **O(n²)**;
- cu liste de adiacență: **O(n + m)**.

### Exemplu

Pe graful de exemplu, pornind din nodul 0 (graf orientat), DFS vizitează: `0 1 2 3 4`.

Se merge din 0 în 1, din 1 în 2, din 2 în 3, din 3 în 4. Nodul 4 are arcul spre 0, dar 0 este deja vizitat, deci parcurgerea se întoarce.

---

## 8. Parcurgerea în lățime (BFS)

**BFS** (*Breadth-First Search*) pornește dintr-un nod și vizitează mai întâi toți **vecinii** lui, apoi vecinii vecinilor, și tot așa, **nivel cu nivel**. Folosește o **coadă** (structură FIFO).

**Nivelul** unui nod este numărul minim de muchii de la nodul de start până la el.

### Algoritm

1. Se pune în coadă nodul de pornire și se marchează ca vizitat.
2. Cât timp coada nu este goală: se extrage un nod `v`, se prelucrează, iar toți vecinii lui nevizitați se marchează ca vizitați și se adaugă în coadă.

### Pseudocod

```
BFS(start):
    pentru fiecare nod i:  viz[i] = 0
    viz[start] = 1
    adaugă start în coadă
    cât timp coada nu este goală:
        v = extrage din coadă
        prelucrează v
        pentru fiecare vecin w al lui v:
            dacă viz[w] == 0:
                viz[w] = 1
                adaugă w în coadă
```

### Implementare cu matrice de adiacență

Fiecare nod intră în coadă cel mult o dată, deci o coadă ca tablou de dimensiune `n` este suficientă.

```c
void bfs_matrice(Graf g, int start) {
    int viz[MAX] = {0};
    int coada[MAX], prim = 0, ultim = 0;

    viz[start] = 1;
    coada[ultim++] = start;
    while (prim < ultim) {
        int v = coada[prim++];
        printf("%d ", v);
        for (int w = 0; w < g.n; w++)
            if (g.m[v][w] == 1 && !viz[w]) {
                viz[w] = 1;
                coada[ultim++] = w;
            }
    }
}
```

### Implementare cu liste de adiacență

```c
void bfs_liste(int start) {
    int viz[MAX] = {0};
    int coada[MAX], prim = 0, ultim = 0;

    viz[start] = 1;
    coada[ultim++] = start;
    while (prim < ultim) {
        int v = coada[prim++];
        printf("%d ", v);
        for (Nod *p = lista[v]; p != NULL; p = p->urm)
            if (!viz[p->info]) {
                viz[p->info] = 1;
                coada[ultim++] = p->info;
            }
    }
}
```

### Complexitate

- cu matrice de adiacență: **O(n²)**;
- cu liste de adiacență: **O(n + m)**.

### Exemplu

Pe graful de exemplu, pornind din nodul 0:

| Graf | Ordinea BFS |
|---|---|
| orientat | `0 1 2 3 4` |
| neorientat | `0 1 2 4 3` |

În varianta neorientată, nodul 0 are vecinii 1, 2 și 4, deci aceștia sunt vizitați primii. Nodul 3 apare abia pe nivelul următor.

---

## 9. DFS versus BFS

| | DFS | BFS |
|---|---|---|
| Strategie | În adâncime: merge cât de departe poate pe o ramură | În lățime: nivel cu nivel |
| Structură folosită | Recursivitate (stiva apelurilor) | Coadă |
| Complexitate (liste) | O(n + m) | O(n + m) |
| Complexitate (matrice) | O(n²) | O(n²) |
| Cale cea mai scurtă (graf neponderat) | Nu o garantează | O găsește |
| Implementare | Mai scurtă | Puțin mai lungă |

Ambele parcurgeri vizitează toate nodurile **accesibile** din nodul de start:

- în graful **neorientat**, nodurile din aceeași componentă conexă cu nodul de start;
- în graful **orientat**, nodurile la care se poate ajunge din nodul de start. Acestea nu formează neapărat o componentă tare conexă.

Pentru a vizita **toate** nodurile grafului, parcurgerea se repetă din fiecare nod rămas nevizitat:

```c
int viz[MAX] = {0};
int componente = 0;
for (int i = 0; i < g.n; i++)
    if (!viz[i]) {
        componente++;
        dfs_matrice(g, i, viz);     /* sau bfs */
    }
printf("Componente conexe: %d\n", componente);
```

---

## 10. Aplicații ale parcurgerilor

Ambele parcurgeri, în timp `O(n + m)` pe liste de adiacență, permit rezolvarea următoarelor probleme:

- **verificarea conectivității dintre două noduri**: se pornește o parcurgere din primul nod și se verifică dacă al doilea a fost vizitat;
- **verificarea faptului că un graf este conex**: o singură parcurgere trebuie să viziteze toate nodurile;
- **determinarea componentelor conexe** (graf neorientat);
- **determinarea unui arbore (sau a unei păduri) de acoperire**: muchiile parcurse la vizitarea nodurilor unei componente formează un *arbore de acoperire*, iar arborii tuturor componentelor formează o *pădure de acoperire*;
- **detectarea ciclurilor**.

Specifice BFS:

- **distanța minimă și calea cea mai scurtă** de la un nod de start la toate celelalte (în graf neponderat, lungimea măsurată în număr de muchii);
- **verificarea faptului că un graf este bipartit**;
- baza metodei de calcul al **fluxului maxim** (Ford-Fulkerson), în rețele de transport.

Exemplu de aplicație practică: un *web crawler* (partea unui motor de căutare care colectează date) explorează graful documentelor hipertext: nodurile sunt paginile, iar arcele sunt hiperlegăturile dintre ele.

### Verificarea conectivității cu DFS (exemplu complet)

```c
int viz[MAX] = {0};
dfs(g, x, viz);             /* marchează tot ce se poate ajunge din x */

if (viz[y])
    printf("Nodurile %d si %d sunt conectate.\n", x, y);
else
    printf("Nodurile %d si %d NU sunt conectate.\n", x, y);
```

În graful orientat, „conectate" înseamnă că există o cale **de la** `x` **la** `y`.

---

## 11. Fișierele din proiect

| Fișier | Conținut |
|---|---|
| `graf.in` | Graf cu 5 noduri și 8 muchii/arce (figura din laborator). |
| `graf_2comp.in` | Graf cu 7 noduri și 6 muchii, în 2 componente conexe (pentru testul de conectivitate). |
| `bfs_simplu.c` | BFS cu matrice de adiacență (`struct Graf`) și cu liste de adiacență. |
| `dfs_simplu.c` | DFS cu matrice de adiacență (`struct Graf`) și cu liste de adiacență. |
| `conectate_simplu.c` | Verifică dacă două noduri sunt conectate, cu DFS. |
| `conectate_bfs_simplu.c` | Verifică dacă două noduri sunt conectate, cu BFS. |
| `bfs.c`, `dfs.c` | Variante complete: matrice, liste dinamice și liste statice, cu citire/scriere în fișiere. |

**Format `graf.in`:** prima linie conține `n m`, apoi `m` linii cu câte o pereche `x y` (noduri numerotate de la 0 la n-1).

**Compilare și rulare** (exemplu):

```bash
gcc bfs_simplu.c -o bfs_simplu
./bfs_simplu
```

Tipul grafului (orientat sau neorientat) se alege din `#define ORIENTAT` de la începutul fiecărui program: `0` pentru neorientat, `1` pentru orientat.
