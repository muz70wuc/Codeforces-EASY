# Codeforces C++-Vorlage

[`main.cpp`](./main.cpp) ist eine persönliche C++-Vorlage für Wettbewerbe auf Codeforces. Sie enthält wiederverwendbare Hilfsfunktionen, Algorithmen und Datenstrukturen, aber **keine Lösung für eine konkrete Aufgabe**. Dieses Dokument beschreibt die derzeit in `main.cpp` vorhandenen Namen und ihre Verwendung.

## Verwendung im Contest

1. Lies die Aufgabenstellung sorgfältig: Eingabeformat, Testfallzahl, Wertebereiche, Zeit- und Speicherlimit.
2. Öffne `main.cpp` und schreibe die Lösung in `main()`.
3. Passe die Testfall-Schleife am Dateiende an das Aufgabenformat an. Aktuell steht dort:

   ```cpp
   int main() {
       fastio;
       int schleife = 1;
       cin >> schleife;
       while (schleife--) {
           // Lösung für einen Testfall
       }
       return 0;
   }
   ```

   - Gibt es `t` Testfälle und steht `t` am Anfang der Eingabe, lies es ein und verarbeite jeden Fall in der Schleife.
   - Gibt es nur einen Testfall ohne vorangestellte Anzahl, entferne `cin >> schleife;`; dann wird der Schleifenrumpf einmal ausgeführt.
   - Bei anderen Eingabeformaten muss die Schleife entsprechend der Aufgabenstellung geändert werden. Übernimm die vorhandene Eingabe nicht blind.
4. Lies alle Daten für einen Fall ein, berechne die Antwort und gib sie exakt im geforderten Format aus.
5. Übernimm Hilfsfunktionen nur, wenn ihre Annahmen zur Aufgabe passen. Prüfe insbesondere Indexierung, Gewichtsvoraussetzungen, Modulo und Wertebereiche.
6. Teste mit den Beispielen sowie mit Grenzfällen.
7. Reiche auf Codeforces den **vollständigen, angepassten Inhalt** von `main.cpp` ein. Verwende GNU C++17 oder neuer. `bits/stdc++.h` ist eine GNU-Erweiterung und nicht portables ISO C++.

### Lokal kompilieren und testen

```bash
g++ -std=c++17 -O2 -pipe main.cpp -o main
./main
```

Eingabe aus einer Datei:

```bash
./main < input.txt
```

Alternativ kann das Programm eine Datei direkt mit `ifstream` lesen. In `main.cpp` steht dafür ein auskommentiertes Beispiel mit `getline`; zum Verwenden muss es angepasst und aktiviert werden. Ersetze `"filename.txt"` durch den Dateinamen und lies die Zeilen im Schleifenrumpf weiter:

```cpp
ifstream MyReadFile("input.txt");
string myText;
while (getline(MyReadFile, myText)) {
    // Zeile verarbeiten
}
```

Der Dateiname ist relativ zum Arbeitsverzeichnis, aus dem das Programm gestartet wird. Für `ifstream` wird `<fstream>` benötigt (bei der Vorlage ist der Header bereits über `bits/stdc++.h` enthalten).

## Typen, Konstanten und Makros

### Typ-Aliase und Konstanten

| Name | Bedeutung |
|---|---|
| `ll` | Alias für `long long`, für größere ganzzahlige Werte. |
| `ld` | Alias für `long double`. |
| `pii` | Alias für `pair<int,int>`, häufig für Knoten-Gewicht-Paare oder zwei Indizes. |
| `INF` | `1'000'000'000`, ganzzahliger Platzhalter für „unendlich“ und Grenzwert in einigen Hilfsstrukturen. |
| `LINF` | `4'000'000'000'000'000'000LL`, großer `ll`-Platzhalter für „unendlich“. |
| `MOD` | `1'000'000'007`, Standard-Modul der Vorlage und von `ModInt`. |

`INF` und `LINF` sind Platzhalter, keine magischen Werte: Wähle sie passend zu den Grenzen der Aufgabe und prüfe vor Additionen, ob ein Wert als erreichbar behandelt werden darf.

### Makros

| Makro | Verwendung |
|---|---|
| `fastio` | Fügt `ios::sync_with_stdio(false); cin.tie(nullptr);` ein. Einmal am Anfang von `main()` verwenden. |
| `all(x)` | Liefert `x.begin(), x.end()` für Funktionen wie `sort`, `fill` oder `reverse`. |
| `rall(x)` | Liefert `x.rbegin(), x.rend()`, zum Beispiel für Sortierung in umgekehrter Reihenfolge. |
| `sz(x)` | Größe von `x` als `int`. Für Container; bei sehr großen Größen kann die Umwandlung von `size_t` überlaufen. |
| `dp_lower_bound(x,i,y)` | `lower_bound`-Position für den Wert `x[(i)-1] - y` in `x`; gedacht für sortierte Arrays und eine bestimmte DP-Indexierung. Prüfe die verwendete Indexbasis und den Zugriff `x[i-1]`. |
| `dp_min(x,i,j,y)` | Kurzform für `min(x[i], x[j] + y)`, etwa für einen Übergang mit Kosten `y`. |
| `matrix(T)` | Schreibweise für `vector<vector<T>>`. |
| `dp_vector(n,m,T)` | Erzeugt eine `n`-mal-`m`-Matrix vom Typ `T`, mit Nullen initialisiert. |
| `ff(start,n,start2,m)` | Zwei inklusive `int`-Schleifen mit Zählvariablen `i` und `j`. |
| `fff(start,n,start2,m,start3,o)` | Drei inklusive `int`-Schleifen mit Zählvariablen `i`, `j` und `l`. |
| `coun(a)` | **Derzeit fehlerhaft:** Expandiert zu `count(a.begin(), a.end())`, dem ein Suchwert fehlt. Nicht verwenden; für Vorkommen `count(all(a), wert)` schreiben. |
| `coun0(a)` | Zählt Elemente gleich `0` in `a`. |

Die Schleifenmakros deklarieren feste Variablen (`i`, `j`, `l`) und sind nicht für verschachtelte oder überlappende Verwendung gedacht. Bei Bedarf normale Schleifen verwenden.

### Kurze Anwendungsbeispiele

```cpp
vector<int> a = read_array<int>(n);
sort(all(a));                 // aufsteigend
sort(rall(a));                // absteigend
cout << sz(a) << '\n';
print_array(a);
```

```cpp
vector<tuple<int,int>> edges = read_tuples<int,int>(m);
auto g = build_undirected_graph_unweighted(n, edges);
vector<int> dist = bfs_unweighted(1, g);
```

```cpp
DSU dsu(n);
if (dsu.unite(u, v)) {
    // Zwei zuvor getrennte Komponenten wurden verbunden.
}
```

`ff` und `fff` können inklusive Schleifen verkürzen, sind aber wegen ihrer festen Variablennamen fehleranfälliger als normale `for`-Schleifen.

## Allgemeine Hilfsfunktionen

| Funktion | Beschreibung |
|---|---|
| `sort_vec(v, Cmp::Up)` / `sort_vec(v, Cmp::Down)` | Sortiert einen Vektor auf- bzw. absteigend. |
| `sort_vec(v, cmp, key)` | Sortiert nach dem von `key(element)` gelieferten Schlüssel; `cmp` wählt auf- oder absteigend. Der Schlüssel muss eine strikte Sortierreihenfolge ermöglichen. |
| `Cmp::Up`, `Cmp::Down` | Werte des Sortier-Enums für `sort_vec`. |
| `difference(a,b)` | Gibt den absoluten Abstand zweier Werte desselben Typs zurück. Bei vorzeichenbehafteten Typen kann `a-b` oder `b-a` bei extremen Werten überlaufen. |
| `gcdll(a,b)` | Euklidischer Algorithmus für den größten gemeinsamen Teiler von zwei `ll`. |
| `lcm(a,b)` | Kleinstes gemeinsames Vielfaches; liefert `0`, wenn einer der Werte `0` ist. Das Ergebnis kann bei großen Werten überlaufen. |
| `letter_to_number(c)` | Wandelt `a`–`z` oder `A`–`Z` in `1`–`26` um; für andere Zeichen `-1`. |
| `string_to_numbers(s)` | Wandelt Buchstaben mit `letter_to_number` um und ignoriert Nicht-Buchstaben. |

## Ein-/Ausgabe für Container

| Funktion | Beschreibung |
|---|---|
| `read_array<T>(n)` | Liest `n` Werte des Typs `T` aus `cin` und gibt einen `vector<T>` zurück. Beispiel: `auto a = read_array<int>(n);`. |
| `read_matrix<T>(n,m)` | Liest eine Matrix mit `n` Zeilen und `m` Spalten des Typs `T`. |
| `read_tuples<Types...>(m)` | Liest `m` Tupel; die Tupeltypen werden über die Template-Argumente angegeben, z. B. `read_tuples<int,int,long long>(m)`. |
| `print_array(a)` | Gibt die Werte mit Leerzeichen getrennt aus und beendet die Zeile mit einem Zeilenumbruch. Für einen leeren Vektor wird nichts ausgegeben. |
| `print_array_one_based(a)` | Implementiert derzeit dieselbe Ausgabe wie `print_array`; die Funktion entfernt **keinen** Index `0`. |
| `print_array_lines(a)` | Gibt jedes Element in einer eigenen Zeile aus. |
| `reset_vec(v,val)` | Setzt alle Elemente von `v` mit `fill` auf `val`; Standardwert ist `0`. |

## Dynamische Programmierung

Die DP-Templates erzeugen und initialisieren das DP-Array und rufen benutzerdefinierte Callbacks auf. Die Übergänge selbst müssen passend zur Aufgabe implementiert werden.

| Template | Verhalten und Callback-Vertrag |
|---|---|
| `dp_1d_template(n, dp, init, step)` | Setzt `dp` auf `n+1` Default-Werte, ruft `init(dp)` auf und danach `step(i,dp)` für `i=0..n-1`. |
| `dp_2d_template(n,m,dp,init,trans)` | Erzeugt `(n+1) × (m+1)`, ruft `init(dp)` auf und danach `trans(i,j,dp)` für `i=1..n`, `j=1..m`. |
| `dp_2d_roll_template(n,m,dp2,init_row,trans_cell)` | Erzeugt zwei Zeilen mit je `m+1` Elementen. Initialisiert Zeile `0`, dann für `i=1..n` die Zeile `i&1` und berechnet Zellen `j=1..m`. `dp2[i&1]` ist die aktuelle und `dp2[(i-1)&1]` die vorherige Zeile. |
| `dp_3d_template(n,m,o,dp,init,trans)` | Erzeugt ein `(n+1) × (m+1) × (o+1)`-Array und ruft `trans(i,j,l,dp)` für `i=0..n-1`, `j=0..m`, `l=0..o` auf. Die Callback-Indizes sind absichtlich nicht alle gleich begrenzt; Übergänge und Zielindizes sorgfältig prüfen. |
| `dp_mask_template(full,dp,init_all,trans_mask)` | Erzeugt `full` Zustände, initialisiert sie und ruft `trans_mask(mask,dp)` für `mask=0..full-1` auf. Häufig ist `full = 1<<k`. |
| `dp_tree_template(n,g,root,dp,pre,post)` | Erzeugt `dp` mit `n+1` Elementen und führt eine rekursive DFS aus: `pre(v,parent,dp)` vor den Kindern, `post(v,parent,dp)` danach. Für einen Baum verwenden; die Traversierung merkt sich nur den Elternknoten. |

## Graphen erzeugen und durchsuchen

Die Graph-Builder reservieren jeweils `n+1` Adjazenzlisten; sie sind daher typischerweise für **1-basierte Knoten `1..n`** gedacht. Eingabekanten werden als Tupel übergeben.

| Funktion | Eingabe und Rückgabe |
|---|---|
| `build_undirected_graph(n, edges)` | Ungerichteter gewichteter Graph; `edges` enthält `(u,v,w)`, Rückgabe `g[v]` enthält `(nachbar, gewicht)` als `pii`. |
| `build_directed_graph(n, edges)` | Gerichteter gewichteter Graph mit denselben `(u,v,w)`-Tupeln; speichert nur `u -> v`. |
| `build_undirected_graph_indexed(n, edges)` | Ungerichteter gewichteter Graph mit Kantenindex; Adjazenzeintrag `(nachbar, gewicht, index)`. Kantenindizes sind 1-basiert und entsprechen der Position in `edges` plus eins. |
| `build_directed_graph_indexed(n, edges)` | Gerichtete Variante mit `(nachbar, gewicht, index)`. |
| `build_undirected_graph_unweighted(n, edges)` | Ungerichteter Graph aus `(u,v)`-Tupeln; `g[v]` enthält Nachbarn. |
| `build_directed_graph_unweighted(n, edges)` | Gerichteter ungewichteter Graph aus `(u,v)`-Tupeln. |
| `build_undirected_graph_unweighted_indexed(n, edges)` | Ungerichteter ungewichteter Graph; Einträge `(nachbar, kantenindex)`, Index ab `1`. |
| `build_directed_graph_unweighted_indexed(n, edges)` | Gerichteter ungewichteter Graph mit `(nachbar, kantenindex)`. |
| `compress(a)` | Koordinatenkompression eines `vector<int>`: gleiche Werte erhalten denselben komprimierten Rang ab `0`. Die Funktion gibt nur die komprimierten Werte zurück, nicht die sortierte Werteliste. |
| `topo_sort(g)` | Kahn-Topological-Sortierung für einen 1-basierten gerichteten Graphen. Gibt eine Reihenfolge zurück; ist der Graph zyklisch, enthält sie nicht alle Knoten. |
| `dfs_unweighted(v,g,visited)` | Markiert alle von `v` erreichbaren Knoten rekursiv in `visited`. |
| `bfs_unweighted(start,g)` | BFS-Distanzen in Kantenanzahl von `start`; nicht erreichbare Knoten erhalten `INF`. |
| `dfs_weighted(v,g,visited)` | Rekursive Erreichbarkeitssuche in einer Adjazenzliste aus `(nachbar, gewicht)`; Gewichte werden ignoriert. |
| `bfs01(n,g,s)` | Kürzeste Wege mit 0-1-BFS; **alle** Kantengewichte müssen `0` oder `1` sein. Nicht erreichbare Distanzen sind `INF`. |
| `dijkstra(start,g)` | Kürzeste Distanzen mit Dijkstra auf gewichteten Adjazenzlisten; Gewichte müssen nichtnegativ sein. Nicht erreichbare Werte sind `LINF`. |
| `dijkstra_with_path(start,g)` | Dijkstra mit Rückgabe `{dist,parent}`. `parent[v]` ist der Vorgänger auf einem gefundenen kürzesten Weg, `-1` falls keiner gesetzt ist. |
| `dijkstra_with_edges(start,g,edges)` | Dijkstra mit Kantenindizes; Rückgabe `{dist,chosen_edge}`. Bei gleicher Distanz wird anhand des Gewichts eine Kante bevorzugt. Kantenindizes in der Adjazenzliste müssen 1-basiert zu `edges` passen. |
| `reconstruct_path(target,parent)` | Läuft von `target` über `parent` bis `-1`, kehrt die gesammelten Knoten um und gibt den Pfad zurück. `parent` muss gültig sein; bei unerreichbarem Ziel entsteht üblicherweise nur `{target}`. |
| `bipartite_dfs(g)` | Prüft per DFS, ob ein ungewichteter, 1-basierter Graph bipartit ist; unterstützt auch unzusammenhängende Graphen. |

### Graph- und Baumstrukturen

#### Disjoint Set Union (Union-Find)

Alle DSU-Konstruktoren `...(n)` legen Plätze für Indizes `0..n` an. Die Standard-Union-Find-Strukturen verwenden Vereinigung nach Größe; die Varianten mit Potenzial/XOR speichern zusätzlich Beziehungen zum Repräsentanten.

| Struktur / Methode | Beschreibung |
|---|---|
| `DSU(n)` | Initialisiert `n+1` einzelne Mengen. |
| `DSU::find(x)` | Liefert den Repräsentanten mit Pfadkompression. |
| `DSU::unite(a,b)` | Vereinigt die Mengen; `true`, wenn sie vorher verschieden waren. |
| `DSU::size(x)` | Größe der Menge, die `x` enthält. |
| `DSURollback(n)` | Rollback-DSU ohne Pfadkompression; jede `unite`-Operation legt einen Eintrag auf `st`. |
| `DSURollback::find(x)` | Liefert den Repräsentanten ohne Kompression. |
| `DSURollback::unite(a,b)` | Vereinigt zwei Mengen und protokolliert die Änderung; auch bei bereits gleicher Menge wird ein No-op-Eintrag gespeichert. |
| `DSURollback::rollback()` | Macht genau den letzten `unite`-Aufruf rückgängig. Nur aufrufen, wenn `st` nicht leer ist. |
| `DSUPotential(n)` | DSU für additive Differenzbedingungen. `diff[x]` speichert den Wertunterschied zum Elternknoten. |
| `DSUPotential::find(x)` | Gibt `{repr, value[x]-value[repr]}` zurück und komprimiert den Pfad. |
| `DSUPotential::unite(a,b,w)` | Fügt die Bedingung `value[a]-value[b]=w` hinzu. Bei bereits verbundenen Knoten prüft die Methode die Konsistenz und gibt das Ergebnis zurück. |
| `DSUPotential::get(x)` | Gibt den aufsummierten Potenzialunterschied `value[x]-value[repr]` zurück. |
| `DSUBipartite(n)` | DSU mit Parität zum Repräsentanten für Bedingungen, dass verbundene Knoten verschiedene Farben haben. |
| `DSUBipartite::find(x)` | Gibt `{repr, parity(x,repr)}` zurück und komprimiert. |
| `DSUBipartite::unite(a,b)` | Erzwingt unterschiedliche Farben für `a` und `b`; gibt bei bereits verbundener Komponente zurück, ob die Bedingung konsistent ist. |
| `DSUXor(n)` | DSU für XOR-Beziehungen. |
| `DSUXor::find(x)` | Gibt `{repr, xor(x,repr)}` zurück und komprimiert. |
| `DSUXor::unite(a,b,w)` | Fügt `value[a] XOR value[b] = w` hinzu oder prüft die Konsistenz, falls bereits verbunden. |
| `DSUSnapshot(n)` | Rollback-DSU mit Markierungen in `hist`. Keine Pfadkompression. |
| `DSUSnapshot::find(x)` | Liefert den Repräsentanten ohne Kompression. |
| `DSUSnapshot::snapshot()` | Setzt eine Rücksetzmarke auf den aktuellen Stand. |
| `DSUSnapshot::unite(a,b)` | Vereinigt Mengen; protokolliert auch No-op-Vereinigungen, gibt selbst keinen Status zurück. |
| `DSUSnapshot::rollback()` | Macht Änderungen bis zur letzten Snapshot-Markierung rückgängig und entfernt die Markierung. |

#### SCC, Brücken und Centroid Decomposition

| Struktur / Methode | Beschreibung |
|---|---|
| `SCC(n,edges)` | Initialisiert Kosarajus Algorithmus mit gerichteten `(u,v)`-Kanten. |
| `SCC::init(n,edges)` | Setzt Graph und transponierten Graph neu auf. |
| `SCC::dfs1(v)` / `SCC::dfs2(v)` | Interne DFS-Läufe für die beiden Kosaraju-Pässe. |
| `SCC::get_scc()` | Gibt eine Liste stark zusammenhängender Komponenten zurück; jede Komponente ist ein Knotenvektor. |
| `count_paths_from_start(n,edges,start,cap)` | Zählt gerichtete Pfade vom Start zu allen Knoten. Nicht erreichbar: `0`; erreichbarer Knoten in/unter einem erreichbaren Zyklus: `-1`; endliche Anzahl sonst. Standardstart `1`. `cap=-1` bedeutet nicht kappen; ein positives `cap` deckelt die Anzahl. Ergebnisse sind 1-basiert indiziert. Für endliche exakte Zählung kann die Zahl sehr groß werden. |
| `Bridges(n,edges)` | Initialisiert Tarjans Brückensuche für einen ungerichteten Graphen. Ergebnisse stehen in `bridges`. |
| `Bridges::init(n,edges)` | Setzt Graph, Zeitstempel und Ergebnisvektor zurück. |
| `Bridges::dfs(v,p)` | Führt DFS ab `v` aus und ergänzt gefundene Brücken. Für alle Komponenten jeweils einmal von einem unbesuchten Knoten aufrufen. Die Implementierung überspringt Kanten zum Elternknoten nach Knoten-ID und ist daher nicht für parallele Mehrfachkanten ausgelegt. |
| `CentroidDecomposition(n,D,g)` | Bereitet eine rekursive Centroid Decomposition eines Baums vor, um Knotenpaare im Abstand `D` zu zählen. `g` wird als Referenz gespeichert; `ans` akkumuliert das Ergebnis. |
| `CentroidDecomposition::dfs_size(v,p)` | Berechnet Teilbaumgrößen unter Ausschluss bereits entfernter Centroids. |
| `CentroidDecomposition::find_centroid(v,p,total)` | Sucht einen Centroid des aktuellen Baumbereichs. |
| `CentroidDecomposition::dfs_collect(v,p,dist,vec)` | Sammelt Entfernungen bis höchstens `D` in `vec`. |
| `CentroidDecomposition::solve_centroid(c)` | Zählt Knotenpaare mit Abstand `D`, deren Pfad über `c` läuft. |
| `CentroidDecomposition::decompose(v)` | Startet die rekursive Zerlegung ab `v` und addiert gezählte Paare zu `ans`. |
| `CentroidDecomposition::get_answer()` | Gibt den bisher akkumulierten Zähler zurück. |

`CentroidDecomposition` ist für einen Baum und typischerweise positive Zieldistanz gedacht; nach jeder Zerlegung wird das Objekt nicht automatisch zurückgesetzt.

#### LCA

| Methode | Beschreibung |
|---|---|
| `LCA(n)` | Legt eine Baumstruktur und Binär-Lifting-Tabelle an. `LOG` ist fest auf `20` gesetzt; das reicht nicht für beliebig große Tiefe. |
| `LCA::add(u,v)` | Fügt eine ungerichtete Baumkante hinzu. |
| `LCA::dfs(v,p)` | Wurzelt den Baum bei `v`, setzt Eltern und Tiefen. Vor einer Anfrage einmal mit passender Wurzel aufrufen; die Eingabe muss ein Baum sein. |
| `LCA::lift(v,d)` | Geht von `v` um `d` Ebenen nach oben. |
| `LCA::lca(a,b)` | Gibt den niedrigsten gemeinsamen Vorfahren von `a` und `b` zurück. |

## Weitere Datenstrukturen

| Struktur / Methode | Beschreibung |
|---|---|
| `ModInt(value)` | Normalisiert einen Wert modulo `MOD`; negative Eingaben werden in den Bereich `[0,MOD)` gebracht. |
| `ModInt::operator+` | Addition modulo `MOD`. |
| `ModInt::operator*` | Multiplikation modulo `MOD`. |
| `SparseTable(a)` | Baut eine Sparse Table für Minimum-Anfragen über einen `vector<ll>`. |
| `SparseTable::query(l,r)` | Minimum im **0-basierten, inklusiven** Intervall `[l,r]`, in `O(1)`. |
| `BIT(n,a)` | Fenwick Tree für `ll`-Summen. Optional wird ein Array `a` mit `n` Elementen geladen. |
| `BIT::init(n,a)` | Initialisiert/überschreibt den Baum; Arraywerte werden als Positionen `1..n` eingefügt. |
| `BIT::add(i,v)` | Addiert `v` an der **1-basierten** Position `i`. |
| `BIT::sum(i)` | Präfixsumme der Positionen `1..i`; `sum(0)=0`. |
| `BIT::range(l,r)` | Summe im **1-basierten, inklusiven** Intervall `[l,r]`. |
| `FenwickTree(n,a)` | Fenwick Tree für `int`-Werte modulo `INF` (also `1'000'000'000`), nicht modulo `MOD`. |
| `FenwickTree::init(n,a)` | Initialisiert den Baum; optionale Werte werden an Positionen `1..n` addiert. |
| `FenwickTree::add(i,val)` | Addiert an **1-basierter** Position `i`, reduziert modulo `INF`. |
| `FenwickTree::sum(i)` | Modulare Präfixsumme `1..i`. |
| `FenwickTree::range(l,r)` | Modulare Summe im **1-basierten, inklusiven** Intervall `[l,r]`. |
| `FenwickInverter(n)` | Spezialisierte Transformation zum Invertieren einer Fenwick-Repräsentation; kein allgemeiner Fenwick-Tree. |
| `FenwickInverter::invert_once(b)` | Wendet eine einzelne Inversion auf einen Vektor an. |
| `FenwickInverter::build(k)` | Baut Funktionskompositionen für Potenzen der einmaligen Inversion auf. |
| `FenwickInverter::invert(b,k)` | Wendet die Inversion `k`-mal per Binärzerlegung an. `k` muss positiv sein; der aktuelle Code verwendet `__builtin_clzll(k)`. |
| `SuffixAutomaton(reserve)` | Initialisiert einen Suffix-Automaten für Zeichen `a` bis `z`; `reserve` ist eine Kapazitätsreservierung. |
| `SuffixAutomaton::State` | Zustand mit Übergängen `next[26]`, Suffixlink `link`, maximaler Länge `len` und Vorkommenszähler `cnt`. |
| `SuffixAutomaton::reset(reserve)` | Setzt den Automaten auf den Startzustand zurück. |
| `SuffixAutomaton::extend(ch)` | Fügt ein Kleinbuchstaben-Zeichen an den repräsentierten String an. Andere Zeichen sind nicht unterstützt. |
| `SuffixAutomaton::propagate_and_max()` | Propagiert Endpositions-Zähler entlang der Suffixlinks und gibt die größte Vorkommenszahl zurück. Den Aufruf nach dem Aufbau einmal ausführen; er verändert Zähler im Automaten. |
| `SegTree(n)` | Iterativer Segmentbaum für `ll`-Summen; `n` ist die Anzahl der Elemente. |
| `SegTree::set(i,v)` | Setzt den Wert an **0-basierter** Position `i` auf `v`. |
| `SegTree::query(l,r)` | Summiert das **0-basierte, halboffene** Intervall `[l,r)`. |

`ModInt` stellt derzeit nur Addition und Multiplikation bereit, nicht Subtraktion, Division oder Potenzierung. Die `FenwickTree`-Moduloarithmetik und `FenwickInverter` sind speziell und sollten nicht mit `MOD` gleichgesetzt werden.

## Zahlen-, Array- und DP-Funktionen

| Funktion | Beschreibung |
|---|---|
| `fib(n)` | Gibt den `(n+1)`-ten Wert der Folge `1,1,2,3,...` zurück (`fib(0)=1`). Für große `n` kann `ll` überlaufen. |
| `modpow(a,e,mod)` | Berechnet `a^e mod mod` mit binärer Exponentiation und `__int128` für Zwischenprodukte. Für `mod==0` wird `0` zurückgegeben; negative Exponenten werden nicht unterstützt. |
| `digit_sum(x)` | Ziffernsumme einer nichtnegativen Dezimalzahl. Negative Eingaben ergeben `0`. |
| `array_product(a)` | Produkt aller Elemente als `ll`; bei leerem Vektor `1`. Überlauf ist möglich. |
| `product_array_mod(a,mod)` | Produkt modulo `mod`; `mod` muss positiv sein. Negative Eingabeelemente werden nicht vollständig normalisiert. |
| `array_sum(a)` | Summe aller Vektorelemente als `ll`. |
| `array_sum_even(a)` | Summe der Elemente an geraden, 0-basierten Indizes `0,2,4,...`. |
| `array_sum_odd(a)` | Summe der Elemente an ungeraden, 0-basierten Indizes `1,3,5,...`. |
| `prefix_sum(a)` | Präfixsummen eines `vector<int>` als `ll`; Rückgabe `pref` hat Länge `n+1`, `pref[0]=0`, und `pref[i]` summiert `a[0..i-1]`. |
| `prefix_sum_1based(a)` | Erwartet ein 1-basiertes Array mit ungenutztem `a[0]`; Rückgabe hat Länge `n`, `pref[i]` summiert `a[1..i]`. |
| `kadane(a)` | Maximale Summe eines **nichtleeren** zusammenhängenden Teilarrays; bei leerem Array wird `-LINF` zurückgegeben. |
| `kadane_positive(a)` | Maximale Teilarraysumme mit erlaubtem leerem Teilarray; Ergebnis ist mindestens `0`. |
| `knapsack_01_value(wt,val,W)` | 0/1-Knapsack: maximaler Wert bei Kapazität `W`. `wt` und `val` müssen gleich lang, Gewichte nichtnegativ und `W` passend sein. Rückgabe ist `int`. |
| `floyd_warshall(n,mat)` | All-Pairs-Kürzeste-Wege für Knoten `1..n`; `mat` muss passend dimensioniert sein und Unerreichbarkeit mit mindestens `LINF` darstellen. |
| `lcs_length(a,b)` | Länge der längsten gemeinsamen Teilsequenz zweier Strings in `O(|a||b|)` Zeit und Speicher. |
| `matrix_chain_multiplication(d)` | Minimale Anzahl skalarer Multiplikationen für Matrixdimensionen `d`; bei `n` Matrizen enthält `d` `n+1` Dimensionen. |
| `cluster_sum(a,n)` | Soll eine positionsgewichtete Summe modulo `1'000'000'007` berechnen. **Derzeit fehlerhaft:** `sum` wird vor der Verwendung nicht initialisiert. Nicht verwenden, bevor die Implementierung korrigiert wurde. `n` muss außerdem zur Länge von `a` passen. |
| `isPrime(p)` | Einfache Primzahlprüfung durch Probedivision bis zur Quadratwurzel; für `p<2` `false`. |
| `gsd(n)` | Größter gemeinsamer Teiler der Dezimalziffern eines nichtleeren Ziffernstrings; der Name bedeutet hier nicht String-GCD. |
| `sieve_primes(maxN)` | Sieb des Eratosthenes; gibt `vector<char>` der Länge `maxN+1` zurück, wobei `is_prime[x]` anzeigt, ob `x` prim ist. |

## String- und Musterfunktionen

| Funktion | Beschreibung |
|---|---|
| `build_lps(t)` | KMP-Präfix-/LPS-Tabelle des Musters `t`; 0-basiert, Länge `|t|`. Für ein leeres Muster sind nachfolgende KMP-Aufrufe nicht geeignet. |
| `kmp_occurrences(s,t,lps,one_based)` | Findet alle Vorkommen von `t` in `s` mit KMP. `lps` muss zu `t` gehören. Gibt Startpositionen zurück, standardmäßig 1-basiert, optional 0-basiert. Muster muss nichtleer sein. |
| `z_function(s)` | Gibt das Z-Array zurück: `z[i]` ist die Länge des Präfixes von `s`, das ab Position `i` übereinstimmt; `z[0]` bleibt `0`. Laufzeit `O(|s|)`. |
| `build_e_from_occ(n,m,occ,one_based)` | Baut für jede Textposition das Ende des ersten passenden Mustervorkommens ab dieser Position oder `-1`. `occ` muss sortierte Startpositionen enthalten; Indexbasis und Rückgabegröße richten sich nach `one_based`. |
| `suffix_dp_count(n,e,mod,one_based)` | Berechnet die in der Implementierung definierte Suffix-DP-Anzahl gültiger Intervallauswahlen modulo `mod` und zieht die leere Auswahl ab. `e` muss gemäß der gewählten Indexbasis aus `build_e_from_occ` passen; `mod` muss positiv sein. |
| `first_occurrence_from(s,t)` | Für jede 0-basierte Position in `s` die nächste Startposition `p >= i` eines Vorkommens von `t`, sonst `-1`. Rückgabegröße `|s|`; Laufzeit `O(|s|+|t|)`. `t` muss nichtleer sein. |

## Indexierungs- und Korrektheitshinweise

- Die Graph-Builder und viele Graphalgorithmen erwarten Knoten `1..n` und Vektoren der Länge `n+1`. Stringalgorithmen, `compress`, `SparseTable` und `SegTree` arbeiten dagegen überwiegend 0-basiert.
- Fenwick-Methoden verwenden 1-basierte Positionen; `SparseTable::query` ist 0-basiert und inklusiv; `SegTree::query` ist 0-basiert und rechts exklusiv.
- Rekursive DFS-Verfahren können bei tiefen Graphen/Bäumen den Stack überlasten.
- Prüfe Grenzen und Voraussetzungen der konkreten Aufgabe, statt `INF`, `LINF`, `MOD` oder eine Datenstruktur ungeprüft zu übernehmen.
- Einige Funktionen sind problem- oder indexierungsspezifisch; insbesondere `cluster_sum` und das Makro `coun` sind in der vorliegenden Version fehlerhaft.
