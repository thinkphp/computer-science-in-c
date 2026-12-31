# Arbori AVL

Un **arbore AVL** (numit după inventatorii săi, Adelson-Velsky și Landis) este un **arbore binar de căutare (BST) auto-echilibrat**, în care diferența de înălțime dintre subarborele stâng și cel drept al oricărui nod este de cel mult **1**.

---

## 1. De ce avem nevoie de arbori AVL?

Într-un arbore binar de căutare obișnuit (BST), dacă inserezi elemente deja sortate (de exemplu: `10, 20, 30, 40`), arborele degenerează într-o simplă listă înlănțuită. Căutarea devine lentă, de complexitate $O(n)$.

Arborele AVL rezolvă această problemă **reorganizându-se automat** la fiecare inserare sau ștergere, garantând că înălțimea rămâne logaritmică, iar operațiile de bază (căutare, inserare, ștergere) durează mereu **$O(\log n)$**.

---

## 2. Conceptul-cheie: Factorul de echilibru (Balance Factor)

Fiecare nod din arbore are un **factor de echilibru (BF)**, calculat ca diferența dintre înălțimea subarborelui stâng și înălțimea subarborelui drept:

$$\text{BF} = \text{Înălțime}(\text{Stânga}) - \text{Înălțime}(\text{Dreapta})$$

* **Valori permise:** `-1`, `0` sau `1`.
* **Dezechilibru:** Dacă după o inserare sau ștergere un nod ajunge să aibă `BF = 2` sau `BF = -2`, arborele declanșează o **rotație** pentru a restabili echilibrul.

---

## 3. Cele 4 tipuri de rotații

Rotațiile sunt operații locale care schimbă legăturile dintre câteva noduri fără a strica regula arborilor binari de căutare (`stânga < rădăcină < dreapta`).

1. **Rotația Simplă la Dreapta (cazul Left-Left / LL):** Apare când se inserează un nod în subarborele stâng al copilului stâng. Se rezolvă rotind nodul dezechilibrat spre dreapta.
2. **Rotația Simplă la Stânga (cazul Right-Right / RR):** Apare când se inserează un nod în subarborele drept al copilului drept. Se rezolvă rotind nodul dezechilibrat spre stânga.
3. **Rotația Dublă Stânga-Dreapta (cazul Left-Right / LR):** Apare când se inserează în subarborele drept al copilului stâng. Se face mai întâi o rotație la stânga pe copil, apoi o rotație la dreapta pe nodul dezechilibrat.
4. **Rotația Dublă Dreapta-Stânga (cazul Right-Left / RL):** Apare când se inserează în subarborele stâng al copilului drept. Se face mai întâi o rotație la dreapta pe copil, apoi o rotație la stânga pe nodul dezechilibrat.

---

## 4. Comparație rapidă: BST vs. AVL vs. Red-Black Tree

| Caracteristică | BST Simplu | Arbore AVL | Red-Black Tree |
| :--- | :--- | :--- | :--- |
| **Căutare (cel mai rău caz)** | $O(n)$ | **$O(\log n)$** | $O(\log n)$ |
| **Inserare / Ștergere** | $O(n)$ | $O(\log n)$ | **$O(\log n)$** (mai puține rotații) |
| **Grad de echilibrare** | Niciunul | **Strict** (diferență max. 1) | Moderat (calea cea mai lungă $\le 2 \times$ cea mai scurtă) |
| **Când se folosește** | Date aleatorii, implementări simple | **Căutări foarte frecvente**, inserări/ștergeri mai rare | Inserări și ștergeri frecvente (ex. `std::map` în C++, `TreeMap` în Java) |

---

## 5. Exemplu pas cu pas cu inserări și rotații vizuale (ASCII)

Vom insera pe rând numerele **`30, 20, 10, 25, 28`** într-un arbore AVL gol. La fiecare pas vom nota în paranteză **factorul de echilibru (BF)** al fiecărui nod (`BF = Înălțime_Stânga - Înălțime_Dreapta`).

### Pasul 1: Inserăm `30` și `20`
Inserăm `30` ca rădăcină, apoi `20` în stânga lui `30`.

```text
    30 (BF = 1)
   /
  20 (BF = 0)
```
*Toți factorii de echilibru sunt între -1 și 1. Arborele este echilibrat.*

### Pasul 2: Inserăm `10` → Dezechilibru Left-Left (LL)
Inserăm `10` în stânga lui `20`. Verificăm factorii de echilibru de jos în sus:

```text
      30 (BF = 2)  <-- DEZECHILIBRU! (Stânga are înălțimea 2, Dreapta 0)
     /
    20 (BF = 1)
   /
  10 (BF = 0)
```
* **Diagnostic:** Dezechilibrul este la nodul `30` (`BF = 2`), iar inserarea s-a făcut în **stânga** copilului său **stâng** (`20`). Acesta este cazul **Left-Left (LL)**.
* **Soluție:** Aplicăm o **Rotație Simplă la Dreapta** pe nodul `30` (`20` urcă în locul lui `30`, iar `30` coboară în dreapta lui `20`).

**Rezultat după rotație:**

```text
      20 (BF = 0)
     /  \
(0) 10   30 (BF = 0)
```

### Pasul 3: Inserăm `25`
`25` este mai mare decât `20` (mergem la dreapta) și mai mic decât `30` (mergem la stânga).

```text
      20 (BF = -1)
     /  \
(0) 10   30 (BF = 1)
        /
       25 (BF = 0)
```
*Factorii de echilibru sunt `-1, 0, 1`. Nu este nevoie de nicio rotație.*

### Pasul 4: Inserăm `28` → Dezechilibru Left-Right (LR)
`28` merge la dreapta lui `20`, la stânga lui `30` și la dreapta lui `25`.

```text
      20 (BF = -2)  <-- DEZECHILIBRU! (Stânga are înălțimea 1, Dreapta 3)
     /  \
(0) 10   30 (BF = 2) <-- PRIMUL NOD DEZECHILIBRAT (de jos în sus)
        /
       25 (BF = -1)
         \
          28 (BF = 0)
```
* **Diagnostic:** Urcând de la nodul nou inserat (`28`), primul nod cu BF invalid este **`30`** (`BF = 2`). Nodul `28` a fost inserat în **dreapta** copilului său **stâng** (`25`). Acesta este cazul **Left-Right (LR)**.
* **Soluție:** Aplicăm o **Rotație Dublă Stânga-Dreapta** pe nodul `30` (în doi pași):

**Sub-pasul 4a: Rotație la Stânga pe copilul `25`** (`28` urcă în locul lui `25`):

```text
      20
     /  \
    10   30 (BF = 2)
        /
       28 (BF = 1)
      /
     25 (BF = 0)
```

**Sub-pasul 4b: Rotație la Dreapta pe nodul `30`** (`28` urcă în locul lui `30`, iar `30` coboară în dreapta):

```text
        20 (BF = -1)
       /  \
  (0) 10   28 (BF = 0)
          /  \
     (0) 25   30 (BF = 0)
```
*Acum întregul arbore este perfect echilibrat, păstrând regula BST (`10 < 20 < 25 < 28 < 30`).*

---

## 6. Determinarea tipului de rotație (LL, RR, LR, RL) după semn

Poți stabili exact tipul de rotație doar uitându-te la semnele factorilor de echilibru (BF) ale nodului dezechilibrat și ale copilului său mai înalt.

Folosind convenția standard `BF = Înălțime(Stânga) - Înălțime(Dreapta)`:
* Semnul **pozitiv (`+`)** înseamnă că arborele este mai greu pe **Stânga (L)**.
* Semnul **negativ (`-`)** înseamnă că arborele este mai greu pe **Dreapta (R)**.

### Regula semnelor (Valabilă atât la inserare, cât și la ștergere)
Când găsești primul nod **A** cu `BF = +2` sau `-2`, te uiți la copilul său mai înalt **B** (copilul stâng dacă `BF(A) = +2`, sau copilul drept dacă `BF(A) = -2`):

| Semn nod A | Semn copil B | Caz | Rotație necesară |
| :--- | :--- | :--- | :--- |
| **`+2`** (Stânga) | **`+1`** (sau `0`) | **LL** (Același semn) | **Simplă la Dreapta** pe A |
| **`-2`** (Dreapta) | **`-1`** (sau `0`) | **RR** (Același semn) | **Simplă la Stânga** pe A |
| **`+2`** (Stânga) | **`-1`** (Semne opuse) | **LR** | **Dublă Stânga-Dreapta** (Stânga pe B, apoi Dreapta pe A) |
| **`-2`** (Dreapta) | **`+1`** (Semne opuse) | **RL** | **Dublă Dreapta-Stânga** (Dreapta pe B, apoi Stânga pe A) |

### De ce este această metodă mai bună decât comparația valorilor?
* **La inserare:** Ambele metode merg (poți compara cheia inserată sau te poți uita la semne). De exemplu, la **Pasul 4** de mai sus, nodul `30` avea **`BF = +2`** și copilul său stâng `25` avea **`BF = -1`** → semne opuse (`+` și `-`) → **LR**.
* **La ștergere:** Nu mai ai o „cheie inserată” după care să te ghidezi, iar copilul B poate avea și **`BF = 0`**. Regula semnelor funcționează universal în ambele situații (când B are `0`, se tratează ca rotație simplă — LL sau RR).

### Regula mnemotehnică scurtă
* **Semne identice** (`+` cu `+` sau `-` cu `-`) → Linie dreaptă → **1 singură rotație** (în direcția opusă semnului).
* **Semne opuse** (`+` cu `-` sau `-` cu `+`) → Cotitură (zig-zag) → **2 rotații** (prima în direcția copilului B, a doua în direcția părintelui A).

### References 

https://www.w3schools.com/dsa/dsa_data_avltrees.php
