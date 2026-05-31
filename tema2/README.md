# Ostin Tudor-Mihai 325CD

## In cadrul acestei teme, am rezolvat primele 2 probleme:

### - **Prima problema**

Aceasta problema am abordat-o astfel:

In `main`, citesc numarul de noduri, apoi vectorul `v` care contine distantele fiecarui nod in raport cu nodul 1. Creez lista de vectori `levels`, in care grupez nodurile în functie de distanta lor pana la nodul 1. Astfel, `levels[i]` va contine toate nodurile care au distanta `i` pana la nodul 1.

In vectorul `edges` voi construi muchiile grafului, folosindu-ma de functia `edgesBuild`. Aceasta primește ca parametrii vectorul de distante `v` si lista `levels`. 

Determin nivelul maxim pentru a putea acoperi toate distantele din graf, apoi parcurg nivelurile. Daca exista noduri la nivelul `i+1`, dar niciun nod la nivelul `i`, sau daca exista mai mult de o radacina <=> levels[0].size() > 1 inseamna ca nu se poate construi graful si returnez un vector gol.

Altfel, pentru fiecare nod de pe nivelul `i + 1`, il conectez la **primul nod** de pe nivelul anterior -`levels[i][0]`. Astfel, evit crearea excesiva de muchii, respectand limita de `10^6`.

In final, `edgesBuild` returneaza vectorul de muchii. Daca nu se poate construi graful, returnez vectorul gol, afisand -1 in p1.out. Altfel, afisez numarul de muchii ale grafului si muchiile sale. Complexitatea totala a programului este O(N), deoarece depinde doar de numarul de noduri.


### - **A doua problema**

Aceasta problema am abordat-o astfel:

In `main`, citesc numarul de linii, numarul de coloane, pragul diferentei care nu trebuie sa depaseasca `K` si elementele matricei. Apoi, pentru fiecare element din matrice, voi realiza o parcurgere - pe noi nu ne intereseaza ordinea in care este parcursa, ci sa treaca prin toata matricea, astfel putem alege dintre o parcurgere de tip bfs sau dfs, eu preferand cea care are la baza dfs. Acum, voi explica pe larg logica functiei `dfs_modified`.

Aceasta functie primeste ca parametrii matricea, coordonatele elementului din care pornim parcurgerea, numarul de linii, numarul de coloane si pragul diferentei.
Vectorii dRow si dCol sunt vectori de directie, deoarece pe parcursul implementarii, acestia vor fi folositi pentru a putea ajunge la vecinii elementului curent. Spre exemplu, dRow[0] = -1 si dCol[0] = 0 ne ajuta sa determinam elementul care este deasupra elementului curent - ordinea in care voi determina vecinii va fi sus, jos, stanga, dreapta; la baza, este un DFS standard, insa ordinea vecinilor este schimbata in functie de cum am preferat eu sa ii accesez. Initializez stiva si matricea de visited, adaug in stiva elementul si il marchez ca fiind vizitat. De asemenea, pornesc cu maximul si minimul curent ca fiind elementul din care incep parcurgerea, acestea actualizandu-se uterior. Variabila contor cnt va fi folosita pentru a determina aria maxima a suprafetei. 

Cat timp stiva nu este goala, imi extrag coordonatele elementului pe care il voi procesa, apoi il scot din stiva. In urmatorul for, iau vecinii elementului procesat, verific daca sunt valizi folosindu-ma de functia `isValidNeighbor`. Urmatorul pas va fi sa actualizez noul maxim cu maximul dintre maximul curent si vecinul curent al elementului, respectiv sa actualizez noul minim cu minimul dintre minimul curent si vecinul elementului la care ma aflu acum. Daca diferenta dintre noul maxim si noul minim este mai mica sau egala decat pragul K, atunci inseamna ca aria suprafetei se mareste cu o unitate - `cnt++` -, pun vecinul in stiva si il marchez ca fiind vizitat si actualizez minimul actual cu minimul nou, respectiv maximul actual cu maximul nou. In final, voi returna lungimea ariei care va fi reprezentata de valoarea lui cnt.

Repet aceasta parcurgere, pornind din fiecare element, si reactualizez valoarea maxima a ariei in variabila max, care va fi afisata ulterior in p2.out. Complexitatea functiei `dfs_modified` este O(N x M), iar in `main` aceasta e apelata de 2 ori per celula => 2 * N * M apeluri. Inseamna ca, in final, complexitatea intregului program este data de O(N x M) apeluri * O(N x M) per apel = O((N x M)^2).


