#include <iostream>
#include <vector>
#include <sstream>	 //do stringstream
#include <fstream>	 //do ifstream i ofstream
#include <algorithm> //do sort i unique
#include <limits>	 //do limits
#include <string>
#include <cstdio>		 //do printf
#include <unordered_map> //do budowy slownika
using namespace std;
// Struktury danych:
// Struktura wierzcholek:
struct Wierzcholek
{
	int v;					// numer wierzcholka
	vector<int> nastepniki; // wektor nastepnikow (lista sasiadow)
};
struct Graf
{
	int n = 0;						 // liczba wierzcholkow w grafie
	vector<Wierzcholek> wierzcholki; // Wierzcholki w grafie utworzone ze struktury wierzcholek
};
/* vector<Wierzcholek> wierzcholki to obiekt Wierzcholek z numerem v i lista nastepniki
 * Graf to lista wierzcholkow z listami sasiadow
 */
struct Lista_lukow
{			   // Lista lukow do budowy lukow w grafie H
	int n = 0; // liczba wierzcholkow w H
	int a = 0; // liczba lukow w grafie oryginalnym H
	vector<pair<int, pair<int, int>>> luki;
};
/* vector<pair<int,pair<int,int>>> luki:
 * Lista wszystkich lukow w H
 * Kazdy element to:
 * -.first - etykieta (numer wierzcholka z grafu G, ktory zamieniowy jest na luk w H)
 * -.second.first - poczatek luku u w H
 * -.second.second - koniec luku v w H
 * np. luki[i] ={ 7,{2,5} };
 */
// Czy istnieje wsp�lny nast�pnik? Dzia�a na posortowanych listach nastepnikow
bool wspolny_nastepnik(const vector<int> &A, const vector<int> &B)
{			   // const, czyli funkcja nie modyfikuje wektora
	int i = 0; // inicjalizacja indeksow i oraz j
	int j = 0;
	while (i < A.size() && j < B.size())
	{ // dziala dopoki sa elementy do porownania
		if (A[i] == B[j])
		{ // czy trafilismy na wspolny element??
			return true;
		}
		if (A[i] < B[j])
		{		 // element w A jest mniejszy niz element w B
			++i; // wektory sa posortowane rosn�co
		}
		else
		{ // A[i]>B[j]
			++j;
		}
	}
	return false;
}
Graf Czytaj_z_pliku(const string &sciezka)
{
	Graf G;					// utworzenie pustego grafu G
	ifstream plik(sciezka); // otwiera plik o nazwie sciezka plik powi�zany jest z plikiem o nazwie �cie�ka

	if (!plik)
	{ // gdy otwarcie sie nie udalo to wypisuje blad i zwraca pusty graf
		cerr << "Blad otwarcia pliku! " << sciezka << endl;
		return G;
	}
	if (!(plik >> G.n))
	{ // odczytuje ile wierzcholkow ma wczytany graf z pliku.txt
		cerr << "Blad: brak liczby wierzcholkow " << sciezka << endl;
		return G;
	}
	plik.ignore(numeric_limits<streamsize>::max(), '\n');
	// po wczytaniu G.n w strumieniu nadal jest koncowka linii tj. znak ko�ca linii \n
	// ignore pomija wszystko do konca linii(po znaku nowej linii), zeby kolejny getline zaczal sie od nastepnej linii
	// getline zaczyna si� od drugiej linii, a nie od ko�c�wki pierwszej
	G.wierzcholki.resize(G.n); // robi miejsce w wektorze na G.n wierzcholkow
	for (int i = 0; i < G.n; ++i)
	{ // numerujemy wierzcholki od 1 do n (z G.n)
		G.wierzcholki[i].v = i + 1;
	}
	string linia;	  // zmienna linia do wczytywania kolejnych linii tekstu
	int wczytane = 0; // na poczatku nic nie zostalo wczytane
	/*
	 * wczytane to licznik ile linii wierzcholkow udalo sie sparsowac,(przeanalizowac ciag znakow w celu ustalenia struktury logicznej)
	 */
	while (wczytane < G.n && getline(plik, linia))
	{ // warunek while dopoki wczytane<G.n i dopoki nie uda sie wczyta� linii z pliku
		if (linia.empty())
		{ // gdy linia jest pusta to pomijamy
			continue;
		}
		for (char &znak : linia)
		{ // Czyta linie i zmienia znak z : na spacje
			// 1: 2 3 zmienia sie na 1 2 3
			if (znak == ':')
			{
				znak = ' ';
			}
		}
		stringstream ss(linia); // utworzony jest strumien tekstowy ss na podstawie zawartosci linia
		int numer_wierzcholka;
		if (!(ss >> numer_wierzcholka))
		{ // gdy odczyt numeru wierzcholka nie uda sie to pomijam
			continue;
		}
		int s; // to jest kolejny nastepnik, s to numer wierzcholka, do ktorego prowadzi kraw�d�
		while (ss >> s)
		{																  // dopoki z linii da sie wyciagnac kolejna liczbe
			G.wierzcholki[numer_wierzcholka - 1].nastepniki.push_back(s); // dodanie s do listy nastepnikow
		}
		++wczytane; // po przetworzeniu licznik zostaje zwiekszony i przechodzimy do nastepnej linii
	}
	// po wyjsciu z petli wczytane==G.n (liczbie wierzcholkow w grafie)
	for (auto &v : G.wierzcholki)
	{
		sort(v.nastepniki.begin(), v.nastepniki.end()); // sortuje nastepniki w porzadku rosnacym
		// v.out = v.nastepniki.size(); //zwraca liczbe elementow wektora
	}
	return G; // zwrocenie gotowego grafu G
}
void Zapisz_do_pliku(const string &sciezka, const Graf &g)
{
	ofstream plik(sciezka); // utworzony jest strumien do zapisu
	if (!plik)
	{
		cerr << "Nie udalo sie zapisac pliku" << endl;
		return;
	}
	plik << g.n << endl; // w pierwszej linii zapisuje liczbe wierzcholkow
	for (int i = 0; i < g.n; ++i)
	{
		plik << g.wierzcholki[i].v << ":"; // wypisuje numer wierzcholka, np 2:
		for (int x : g.wierzcholki[i].nastepniki)
		{ // dla kazdego nastepnika wypisuje spacje i jego numer np, 2: 3 5
			plik << " " << x;
		}
		if (i + 1 < g.n)
		{ // Gdy to nie jest ostatni wierzcholek dopisuje znak nowej linii dla czytelno�ci
			plik << endl;
		}
	}
}
/* Funkcja wypisz graf dostaje graf i go wypisuje
 * W pierwszej p�tli zaczynam od indeksu 0 (pierwszy element wektora wierzcholki)
 * dop�ki i<g.n wykonuj petle
 * ++i po ka�dej iteracji zwi�kszam i o 1 czy 0,1,2,...g.n-1
 * g.wierzcholki to wektor wszystkich wierzcholkow
 */
void wypisz_graf(const Graf &g)
{ // Funckja przyjmuje parametr typu Graf, & przekazywana jest referencja, wi�c u�ywam grafu, kt�ry dosta�em
	for (int i = 0; i < g.n; ++i)
	{
		cout << g.wierzcholki[i].v << " --> "; // wypisuje numer wierzcholka i -->, np. 2-->
		for (int x : g.wierzcholki[i].nastepniki)
		{					  // petla po elementach wektora
			cout << " " << x; // wypisuje spacje i numer nastepcy
		}
		cout << "\n";
	}
}
/*
* G.wierzcholki - lista wszystkich wierzcholkow
* for (const auto& V : G.wierzcholki): V to referencja do kolejnego wierzcholka z wektora Wierzcholek
* Zakladamy ze V.nastepniki sa posortowane rosnaco, dzieki temu duplikaty stoja obok siebie
* startujemy od i=1, czyli drugiego elementu. Por�wnujemy element o indeksie i z elementem poprzednim i-1
* Je�li dwa s�siaduj�ce elementy s� sobie r�wne to z tego wierzcho�ka wychodz� co najmniej dwie kraw�dzie do tego samego wierzcholka.
Czyli mamy kraw�d� wielokrotn� ,np 2: 5 5 krawedz 2->5 i 2->5
*/
bool Czy1_graf(const Graf &G)
{
	for (const auto &V : G.wierzcholki)
	{
		for (int i = 1; i < V.nastepniki.size(); ++i)
		{
			if (V.nastepniki[i] == V.nastepniki[i - 1])
			{
				return false;
			}
		}
	}
	return true;
}
bool Czy_Adjoint(const Graf &G)
{
	if (!Czy1_graf(G))
	{
		return false;
	}
	for (int i = 0; i < G.n; ++i)
	{
		const auto &A = G.wierzcholki[i].nastepniki;
		for (int j = i + 1; j < G.n; ++j)
		{
			const auto &B = G.wierzcholki[j].nastepniki;
			/*
			 * Instrukcja if skladaj�ca sie z 4 warunkow:
			 * - !A.empty() - lista nastepnikow A nie jest pusta
			 * - !B.empty() - lista nastepnikow B nie jest pusta
			 * - wspolny nastepnik: A i B maj� przynajmniej jednego wspolnego nastepnika
			 * - A!=B - ca�e listy r�ni� si�
			 */
			if (!A.empty() && !B.empty() && wspolny_nastepnik(A, B) && A != B)
			{
				return false;
			}
		}
	}
	return true;
}
bool czy_liniowy(const Graf &H)
{
	return Czy1_graf(H); // uzywamy po tym, jak sprawdzli�my czy Adjoint, po transformacji sprawdzamy liniowo�� (zakazane podgrafy dadz� kraw�dz wielokrotna)
}
Lista_lukow trans_H(const Graf &G)
{ // transformacja grafu G w graf H (rozpoczecie budowy grafu oryginalnego)
	Lista_lukow H;
	H.a = G.n;			// Liczba wierzcholkow w grafie G (adjoint) jest r�wna liczbie lukow w grafie oryginalnym H
	H.luki.resize(G.n); // rezerwujemy miejsce na wierzcholki, ka�dy wierzcholek G odpowiada jednemu �ukowi w H
	// rozlaczne luki:
	/* Kazdy wierzcholek w G to osobny luk w H na osobnych wierzcholkach
	 * int ID=1, czyli zaczynamy numerowanie wierzcholkow H od 1
	 * H.luki[i].second = { ID, ID+1}:
	 * - poczatek = ID, a koniec ID+1, czyli:
	 * dla i=0, ID=1 daje to nam luk 1->2
	 * dla i=1 ID=3 luk 3->4
	 *  przesuwamy ID o 2, zeby nastepny luk mial zupelnie dwa nowe konce
	 */
	int ID = 1;
	for (int i = 0; i < G.n; ++i)
	{										  // Petla po wierzcholkach G adjoint
		H.luki[i].first = G.wierzcholki[i].v; // przypisujemy etykiete luku w H : to numer wierzcholka z G
		H.luki[i].second = {ID, ID + 1};	  // ustawiamy poczatek i koniec luku w H
		ID = ID + 2;
	}
	unordered_map<int, int> pos; // slownik do przechowywyania par klucz-warto��
	/*
	 * slownik: numer wierzcholka w G -> indeks w H.luki
	 * numer wierzcholka G przypisujemy pos[numer] = i i dzieki temu szybko znajdzie sie pod jakim
	 * indeksem w H.luki jest luk, ktory mu odpowiada
	 */
	pos.reserve(G.n * 2); // rezerwacja miejsca (razy dwa, bo kazdy luk ma dwa konce)
	for (int i = 0; i < G.n; ++i)
	{
		pos[G.wierzcholki[i].v] = i; // dla kazdego wierzcholka jest przypisany jego numer
	}
	// �Sklejanie�: dla ka�dej kraw�dzi a->b w G, lewy koniec �uku b podmieniamy na prawy koniec �uku a
	/* Petla for (int i=0; i<G.n ;++i) po wierzcholkach w G
	 * int right_a = H.luki[i].second.second; prawy koniec luku od a
	 * H.luki[i] to luk w H odpowiadajacy wierzcholkowi w G (temu a)
	 * second.second to koniec luku, i ten koniec jest zapisany do zmiennej right_a
	 * czyli ten fragment zapamietuje prawy koniec luku odpowiadajacego wierzcholkowi a
	 */
	for (int i = 0; i < G.n; ++i)
	{
		int right_a = H.luki[i].second.second; // prawy koniec �uku od a
		/* Petla po nastepnikach a w G: for (int nb : G.wierzcholki[i].nastepniki
		 * int nb to nastepnik badanego wierzcholka
		 */
		for (int nb : G.wierzcholki[i].nastepniki)
		{
			auto it = pos.find(nb); // szukamy w mapie pos, pod jakim indeksem i->H.luki[i] lezy luk odpowiadajacy wierzcholkowi b

			if (it == pos.end())
			{
				throw logic_error("Nieistniejacy nastepnik");
			}									 // asekuracyjnie, gdy nie znaleziono krawedzi
			int j = it->second;					 // indeks �b� w H.luki
			int left_b = H.luki[j].second.first; // left_b to lewy koniec luku odpowiadajcego b w H
			/*
			 * Czyli mamy:
			 * right_a - prawy koniec luku od a w H
			 * left_b - lewy koniec luku od B w H
			 */
			// globalna podmiana wszystkich wyst�pie� �left_b� na �right_a� - sklejanie lukow
			/*Odpowiada to sklejaniu �uk�w: ko�c�wka �uku reprezentuj�cego �uk a w H
			 * staje si� wierzcho�kiem, od kt�rego zaczyna si� �uk reprezentuj�cy �uk b, je�li
			 * w G istnieje �uk a->b
			 *
			 */
			for (auto &e : H.luki)
			{ // przechodzimy po wszystkich lukach w H
				if (e.second.first == left_b)
				{ // jesli poczatek jakiegos luku to left_b to zamieniamy na right_a
					e.second.first = right_a;
				}
				if (e.second.second == left_b)
				{							   // jesli koniec jakiegos luku to left_b tez zmieniamy na right_a
					e.second.second = right_a; // left_b i right_a to tak naprawde ten sam wezel w H, luk od a konczy sie w wezle, ktory jest jednoczesnie poczatkiem luku od b
				}
			}
		}
	}
	// ID w wierzcholkach H moga sie powtarzac
	vector<int> used;	   // wektor na wszystkie numery wezlow w H, ktore wystepuja jako konce lukow
	used.reserve(2 * H.a); // Kazdy luk ma dwa konce, wiec bedzie 2 * H.a wpisow
	for (const auto &luk : H.luki)
	{
		used.push_back(luk.second.first);  // poczatek luku (u)
		used.push_back(luk.second.second); // koniec luku (v)
	}
	// po petli for wektor used zawiera wszystkie ID wezlow H
	sort(used.begin(), used.end()); // sorujemy wektor used rosnaco
	used.erase(unique(used.begin(), used.end()), used.end());
	/*
	 * sortujemy przed, zeby usunac duplikaty bedace obok siebie
	 * np 2 3 3 5 5
	 * Uzywamy unique oraz erase aby usunac duplikaty z wektora
	 * unique z algorithm nie zmienia rozmiaru wektora, przesuwa wszystkie rozne elementy na poczatek, tak zeby miedzy nimi nie bylo dwoch sasiednich rownych elementow
	 * np vector<int> used ={2,3,5,5}
	 * po wykonaniu unique : {2 3 5 5}
	 * unique zwraca iterator it, ktory wkskazuje na pierwszy element za unikalna czescia (smieci)
	 * erase(..., end()) ucina koniec wektora, ktory zawiera powtorzenia
	 * przyklad: {1 4 4 6 1 4 6 1 6}, po sort: {1 1 1 4 4 4 6 6 6}
	 * po unique + erase : {1 4 6}
	 * wektor used staje sie zbiorem wszystkich roznych unikalnych wierzcholkow H, ktore faktycznie wystepuja jako konce lukow
	 *
	 */
	H.n = used.size();			   // liczba unikalnych ID, czyli liczba wierzcholkow w grafie H
	unordered_map<int, int> remap; // slownik, ktory przemapowuje stare ID na 1...H.n
	remap.reserve(H.n * 2);
	/*
	 * remap to slownik, gdzie staryIDwierzcholkaH to nowy ID wierzcholka H
	 * used zawiera unikalne ID wierzcholkow H, np {3 4 5 }
	 */
	for (int i = 0; i < H.n; ++i)
	{
		remap[used[i]] = i + 1;
	}
	for (auto &e : H.luki)
	{											  // petla przechodzi po kazdym luku
		e.second.first = remap[e.second.first];	  // stary ID wezla u to nowy ID wierzcholka
		e.second.second = remap[e.second.second]; // stary ID wezla v (koniec luku) to nowy ID dla wierzcholka
	}
	return H; // graf oryginalny ma spojna i ciagla numeracje wierzcholkow
}
Graf konwert_luki_wierzcholki(const Lista_lukow &H)
{
	Graf g;					   // tworzy pusty graf
	g.n = H.n;				   // ustawia liczbe wierzcholkow w grafie oryginalnym H
	g.wierzcholki.resize(g.n); // rezerwacja miejsca na wierzcholki
	for (int i = 0; i < g.n; ++i)
	{
		g.wierzcholki[i].v = i + 1; // dla kazdego wierzcholka ustawiam .v=i+1;
	}
	// dodajemy kraw�dzie u->v
	/*
	 * H.luki to wektor lukow: kazdy e ma typ pair<int,pair<int,int>>
	 * e.first etykieta (numer wierzcholka w G)
	 * e.second - para {u,v} - konce luku w H
	 * int u = e.second.first (poczatek luku H), v = e.second.second (koniec luku H);
	 * np {5, {2,3} } u=2, v=3
	 */
	for (const auto &e : H.luki)
	{
		int u = e.second.first, v = e.second.second;
		// sprawdzenie czy u jest sensownym numerem wierzcholka
		if (u >= 1 && u <= g.n && v >= 1 && v <= g.n)
		{
			// wierzcholek o numerze u trzymany jest pod indeksem u-1 (v=i+1)
			// dodaje krawedz u-> do grafu g
			g.wierzcholki[u - 1].nastepniki.push_back(v);
		}
	}
	for (auto &ver : g.wierzcholki)
	{
		sort(ver.nastepniki.begin(), ver.nastepniki.end()); // uporzadkowanie listy nastepnikow rosnaco, do czy1_graf
	}
	return g;
}
int main()
{
	string filename;
	cout << "Podaj nazwe pliku z grafem (np. graf.txt):\n";
	if (!(cin >> filename))
	{
		return 0;
	}

	Graf G = Czytaj_z_pliku(filename);
	if (G.n == 0)
	{ // gdy nie ma wierzcholkow zakoncz program
		return 1;
	}

	cout << "\nWCZYTANY GRAF:\n";
	wypisz_graf(G);

	cout << "\n\nWYNIKI:\n";
	if (Czy_Adjoint(G))
	{
		cout << " Adjoint: TRUE\n";
		Lista_lukow aH = trans_H(G); // rozpoczecie transformacji
		Graf H = konwert_luki_wierzcholki(aH);

		// cout << "  line: " << (czy_liniowy(H) ? "TRUE" : "FALSE") << "\n";
		if (czy_liniowy(H))
		{
			cout << " Liniowy: TRUE" << endl;
		}
		else
		{
			cout << " Liniowy: FALSE" << endl;
		}
		cout << "\nGRAF ORYGINALNY H:\n";
		cout << "Etykieta | u --> v\n";
		cout << "-----------------\n";
		for (const auto &e : aH.luki)
		{
			printf("   %-4d | %-2d --> %-2d\n", e.first, e.second.first, e.second.second);
		}
		int kropka = filename.find_last_of('.');
		string out_path = (kropka == string::npos)
							  ? (filename + "_result.txt")
							  : (filename.substr(0, kropka) + "_result.txt");
		Zapisz_do_pliku(out_path, H);
		cout << "\nZapisano graf H do pliku: " << out_path << "\n";
	}
	else
	{
		cout << "  adjoint: FALSE\n";
		cout << "  line: FALSE\n";
	}
	return 0;
}