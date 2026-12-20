Da, există exact 4 cazuri de dezechilibru într-un arbore AVL, iar numele fiecăruia arată traseul (cei doi pași) de la nodul dezechilibrat către subarborele care a crescut prea mult.

Caz	Semnificație	Cum arată structura	Cum se rezolvă
LL	Left-Left (Stânga-Stânga)	Linie dreaptă înclinată spre stânga	1 rotație la dreapta
RR	Right-Right (Dreapta-Dreapta)	Linie dreaptă înclinată spre dreapta	1 rotație la stânga
LR	Left-Right (Stânga-Dreapta)	„Cot” / zig-zag (stânga, apoi dreapta)	2 rotații: stânga pe copil, apoi dreapta pe rădăcină
RL	Right-Left (Dreapta-Stânga)	„Cot” / zig-zag (dreapta, apoi stânga)	2 rotații: dreapta pe copil, apoi stânga pe rădăcină

Răspunsul modului AI pentru Exista 4 dezechilolibreExportă în Foi de calcul

Regula simplă de ținut minte

• Cazurile simetrice (LL și RR): Nodurile formează o linie dreaptă și se rezolvă dintr-o singură rotație în direcția opusă.
• Cazurile mixte (LR și RL): Nodurile formează un zig-zag, așa că prima rotație le „îndreaptă” într-un caz LL sau RR, iar a doua rotație echilibrează arborele.
Vrei să desenăm pas cu pas un exemplu pentru cazurile mai grele (LR și RL) sau să vedem cum se calculează factorul de echilibru pentru fiecare nod?
