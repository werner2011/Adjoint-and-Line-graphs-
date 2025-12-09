// === Nag³ówki standardowe ===
#include <iostream>      // cout/cin
#include <vector>        // vector
#include <string>        // string
#include <sstream>       // stringstream
#include <fstream>       // ifstream/ofstream
#include <algorithm>     // sort
#include <limits>        // numeric_limits
#include <unordered_map> // unordered_map (u¿yte w transformacji)
#include <cstdio>        // printf (styl C)  <-- [zmiana #2: do³¹czamy <cstdio>]

using namespace std;

// === Proste struktury danych ===
struct Wierzcholek {
    int v;                 // numer wierzcholka (1..n)
    int out;               // liczba ³uków wychodz¹cych
    vector<int> next;      // lista nastêpców (posortujemy j¹)
};

struct Graf {
    int n = 0;                     // liczba wierzcho³ków
    vector<Wierzcholek> wierzcholki;
};

struct Lista_lukow {
    int n = 0; // liczba wierzcho³ków w H (po transformacji)
    int a = 0; // liczba ³uków w H
    // para: (etykieta_wG, (u,v)) — etykieta to indeks w G, który zamieniliœmy na ³uk u->v w H
    vector<pair<int, pair<int, int>>> luki;
};

// === Helper: „czy istnieje wspólny nastêpnik?” na POSORTOWANYCH listach ===
// Skan dwoma wskaŸnikami: O(|A| + |B|), zatrzymujemy siê przy pierwszym trafieniu.
// [zmiana #1: zamiast std::set_intersection, które KONSTRUUJE wynik na wyjœciu]
static bool ma_wspolny_nastepnik(const vector<int>& A, const vector<int>& B) {
    size_t i = 0, j = 0;
    while (i < A.size() && j < B.size()) {
        if (A[i] == B[j]) return true;   // bingo — mamy wspólny element
        if (A[i] < B[j]) ++i;           // przesuwamy mniejszy
        else              ++j;
    }
    return false;                        // brak przeciêcia
}

// === I/O: czytanie grafu z pliku ===
// Format: 1. linia: n
//         dalej co najmniej n linii w formacie: "v: a b c ..."
//         UWAGA: liczba 0 wœród nastêpców oznacza „brak nastêpców” i jest ignorowana.
Graf Czytaj_z_pliku(const string& sciezka) {
    Graf G;

    ifstream plik(sciezka);
    if (!plik) {
        cerr << "Blad otwarcia pliku: " << sciezka << "\n";
        return G; // G.n == 0 -> main przerwie dzia³anie
    }

    if (!(plik >> G.n)) {
        cerr << "Blad: brak liczby wierzcholkow w pierwszej linii.\n";
        return G;
    }
    plik.ignore(numeric_limits<streamsize>::max(), '\n'); // zbij koñcówkê linii po n

    // od razu rezerwujemy v=1..n
    G.wierzcholki.resize(G.n);
    for (int i = 0; i < G.n; ++i) {
        G.wierzcholki[i].v = i + 1;
        G.wierzcholki[i].out = 0;
    }

    string linia;
    int wczytane = 0; // liczymy tylko linie „z numerem v”
    while (wczytane < G.n && getline(plik, linia)) {
        if (linia.empty()) continue;

        // zamiana ':' -> ' ' ¿eby ³atwo sparsowaæ „v: a b c”
        for (char& c : linia) if (c == ':') c = ' ';
        stringstream ss(linia);

        int vnum;
        if (!(ss >> vnum)) continue; // brak numeru v w tej linii -> pomiñ

        int s;
        while (ss >> s) {
            if (s != 0) { // 0 = „brak nastêpników”
                G.wierzcholki[vnum - 1].next.push_back(s);
            }
        }
        ++wczytane;
    }

    // posortuj listy i policz out-degree
    for (auto& w : G.wierzcholki) {
        sort(w.next.begin(), w.next.end());
        w.out = (int)w.next.size();
    }

    return G;
}

// === I/O: zapis grafu do pliku (ten sam format) ===
void Zapisz_do_pliku(const string& sciezka, const Graf& g) {
    ofstream plik(sciezka);
    if (!plik) {
        cerr << "Nie udalo sie otworzyc do zapisu: " << sciezka << "\n";
        return;
    }
    plik << g.n << "\n";
    for (int i = 0; i < g.n; ++i) {
        plik << g.wierzcholki[i].v << ":";       // „v:”
        for (int x : g.wierzcholki[i].next) {
            plik << " " << x;                    // kolejne nastêpniki
        }
        if (i + 1 < g.n) plik << "\n";
    }
}

// === Podgl¹d grafu na stdout (dla cz³owieka) ===
void wypiszGraf(const Graf& g) {
    for (int i = 0; i < g.n; ++i) {
        cout << g.wierzcholki[i].v << " ->";
        for (int x : g.wierzcholki[i].next) cout << " " << x;
        cout << "\n";
    }
}

// === Walidacja „1-grafu” (brak krawêdzi wielokrotnych; pêtle dozwolone) ===
// Zak³adamy, ¿e listy s¹ posortowane — wtedy duplikaty s¹siaduj¹ obok siebie.
bool Czy1_graf(const Graf& G) {
    for (const auto& V : G.wierzcholki) {
        for (size_t i = 1; i < V.next.size(); ++i) {
            if (V.next[i] == V.next[i - 1]) return false; // powtórzona krawêdŸ u->w
        }
    }
    return true;
}

// === Test „adjoint” (warunek na nastêpców):
// Je¿eli N+(x) ? N+(y) ? ?, to N+(x) == N+(y).
// (Uwaga: pe³ne rozpoznawanie line-digraphów w literaturze zwykle sprawdza te¿
// symetryczny warunek dla poprzedników; tu zostajemy przy wersji „na nastêpcach”.)
bool czy_Adjoint(const Graf& G) {
    if (!Czy1_graf(G)) return false;

    for (int i = 0; i < G.n; ++i) {
        const auto& A = G.wierzcholki[i].next;   // N+(i)
        for (int j = i + 1; j < G.n; ++j) {
            const auto& B = G.wierzcholki[j].next; // N+(j)
            // jeœli obie listy niepuste i maj¹ wspólny element,
            // to musz¹ byæ identyczne
            if (!A.empty() && !B.empty() && ma_wspolny_nastepnik(A, B) && A != B) {
                return false;
            }
        }
    }
    return true;
}

// === Prosty test „liniowoœci” H: brak krawêdzi wielokrotnych (pêtle OK) ===
bool czy_Liniowy(const Graf& H) {
    return Czy1_graf(H);
}

// === Transformacja „oryginalna” (Twoja logika 2-wêz³owa na wierzcho³ek G) ===
// 1) Ka¿dy v?V(G) daje roz³¹czny ³uk w H: (id, id+1).
// 2) Jeœli w G jest krawêdŸ a->b, to „lewy koniec” ³uku b sklejamy do „prawego koñca” ³uku a.
// 3) Na koñcu remapujemy numery wêz³ów H do gêstych 1..H.n.
Lista_lukow transf_oryginalny(const Graf& G) {
    Lista_lukow H;
    H.a = G.n;
    H.luki.reserve(G.n);

    int nodeIdCounter = 1;
    for (int i = 0; i < G.n; ++i) {
        // etykieta = numer wierzcho³ka G
        H.luki.push_back({ G.wierzcholki[i].v, { nodeIdCounter, nodeIdCounter + 1 } });
        nodeIdCounter += 2;
    }

    // szybka mapa: numer wêz³a G -> indeks w H.luki
    unordered_map<int, int> pos;
    pos.reserve(G.n * 2);
    for (int i = 0; i < G.n; ++i) pos[G.wierzcholki[i].v] = i;

    // „Sklejanie”: dla ka¿dej krawêdzi a->b w G, lewy koniec ³uku b podmieniamy na prawy koniec ³uku a
    for (int i = 0; i < G.n; ++i) {
        int right_a = H.luki[i].second.second; // prawy koniec ³uku od a
        for (int nb : G.wierzcholki[i].next) {
            auto it = pos.find(nb);
            if (it == pos.end()) continue;     // asekuracyjnie
            int j = it->second;                // indeks „b” w H.luki
            int left_b = H.luki[j].second.first;

            // globalna podmiana wszystkich wyst¹pieñ „left_b” na „right_a”
            for (auto& e : H.luki) {
                if (e.second.first == left_b) e.second.first = right_a;
                if (e.second.second == left_b) e.second.second = right_a;
            }
        }
    }

    // Spis u¿ytych identyfikatorów wêz³ów H i domkniêcie numeracji na 1..H.n
    vector<int> used;
    used.reserve(2 * H.a);
    for (const auto& e : H.luki) {
        used.push_back(e.second.first);
        used.push_back(e.second.second);
    }
    sort(used.begin(), used.end());
    used.erase(unique(used.begin(), used.end()), used.end());
    H.n = (int)used.size();

    // remap: stary_id -> [1..H.n]
    unordered_map<int, int> remap;
    remap.reserve(H.n * 2);
    for (int i = 0; i < H.n; ++i) remap[used[i]] = i + 1;

    for (auto& e : H.luki) {
        e.second.first = remap[e.second.first];
        e.second.second = remap[e.second.second];
    }

    return H;
}

// === Pomocniczo: z listy ³uków H budujemy listy s¹siedztwa (Graf H) ===
Graf konwert_luki_wierzcholki(const Lista_lukow& H) {
    Graf g;
    g.n = H.n;
    g.wierzcholki.resize(g.n);
    for (int i = 0; i < g.n; ++i) g.wierzcholki[i].v = i + 1;

    // dodajemy krawêdzie u->v
    for (const auto& e : H.luki) {
        int u = e.second.first, v = e.second.second;
        if (u >= 1 && u <= g.n) {
            g.wierzcholki[u - 1].next.push_back(v);
        }
    }
    for (auto& ver : g.wierzcholki) {
        sort(ver.next.begin(), ver.next.end());
        ver.out = (int)ver.next.size();
    }
    return g;
}

// === Program g³ówny ===
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string filename;
    cout << "Podaj nazwe pliku z grafem (np. graf.txt):\n";
    if (!(cin >> filename)) return 0;

    Graf G = Czytaj_z_pliku(filename);
    if (G.n == 0) return 0;

    cout << "\nWCZYTANY GRAF:\n";
    wypiszGraf(G);

    cout << "\n\nWYNIKI:\n";
    if (czy_Adjoint(G)) {
        cout << "  adjoint: TRUE\n";

        // transformacja G -> H (wg Twojej logiki)
        Lista_lukow aH = transf_oryginalny(G);
        Graf H = konwert_luki_wierzcholki(aH);

        cout << "  line: " << (czy_Liniowy(H) ? "TRUE" : "FALSE") << "\n";

        // wypisz listê ³uków H wraz z etykietami (indeksy w G)
        cout << "\nGRAF ORYGINALNY (luki grafu H):\n";
        cout << "Etykieta | u --> v\n";
        cout << "-----------------\n";
        for (const auto& e : aH.luki) {
            // printf: mamy <cstdio> w nag³ówkach
            printf("   %-5d | %-3d --> %-3d\n", e.first, e.second.first, e.second.second);
        }

        // zapis H do pliku <nazwa>_result.txt
        size_t kropka = filename.find_last_of('.');
        string out_path = (kropka == string::npos)
            ? (filename + "_result.txt")
            : (filename.substr(0, kropka) + "_result.txt");
        Zapisz_do_pliku(out_path, H);
        cout << "\nZapisano graf H do pliku: " << out_path << "\n";
    }
    else {
        cout << "  adjoint: FALSE\n";
        cout << "  line: FALSE\n";
    }

    return 0;
}
