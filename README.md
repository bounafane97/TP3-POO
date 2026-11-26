# TP 6 — Bibliothèques et modules

## Partie A — Bibliothèques manuelles (Linux, GCC)

Depuis ce dossier, compiler les objets et la bibliothèque statique :

```sh
g++ -std=c++23 -Iinclude -c regles.cpp -o regles.o
g++ -std=c++23 -Iinclude -c calculs.cpp -o calculs.o
g++ -std=c++23 -Iinclude -c demo.cpp -o demo.o
ar rcs libuincalculs.a regles.o calculs.o
g++ demo.o -L. -luincalculs -o demo-statique
```

Bibliothèque dynamique et inspections :

```sh
g++ -fPIC -std=c++23 -Iinclude -c regles.cpp -o regles.pic.o
g++ -fPIC -std=c++23 -Iinclude -c calculs.cpp -o calculs.pic.o
g++ -shared regles.pic.o calculs.pic.o -o libuincalculs.so
g++ demo.o -L. -luincalculs -o demo-dynamique
ls -l demo-statique demo-dynamique
nm -C calculs.o
ldd demo-dynamique
nm calculs.o | grep arrondir
echo _ZN3uin8arrondirEdi | c++filt
LD_LIBRARY_PATH=. ./demo-dynamique
./demo-dynamique
```

Sans `LD_LIBRARY_PATH`, le dernier lancement peut échouer car le chargeur ne trouve pas `libuincalculs.so`. Le binaire statique est généralement plus gros puisqu'il embarque le code de la bibliothèque. Dans `nm`, `T` indique un symbole défini et `U` un symbole résolu ailleurs ; `sqrt`/`pow` et d'autres fonctions de bibliothèque sont fournis par des bibliothèques liées. `c++filt` décode `_ZN3uin8arrondirEdi` en `uin::arrondir(double, int)`.

## Partie B — Module nommé

`modules/` contient les fichiers `regles.cppm`, `regles_impl.cpp`, `main.cpp` et le CMakeLists.txt de l'exercice. Depuis ce sous-dossier :

```sh
cmake -S . -B build -G Ninja
cmake --build build
./build/demo
```

Le programme doit afficher `Bien`. Si `export` est retiré devant `namespace uin`, `main.cpp` ne voit plus les déclarations exportées. Une fonction non exportée reste interne au module. Une macro du fragment global n'est pas transmise à l'importateur. La prise en charge dépend de la version de CMake, Ninja et du compilateur.

## Partie C — Temps de compilation

Mesurer localement les durées avant et après l'ajout d'en-têtes précompilés ; elles varient selon la machine, donc il n'existe pas de valeur universelle à inscrire. Exemple d'ajout dans la cible CMake de la bibliothèque :

```cmake
target_precompile_headers(uincalculs PRIVATE <span> <algorithm> <cmath>)
```

Modifier seulement `calculs.cpp` recompile ce fichier puis relie le programme. Modifier `regles.hpp` recompile toutes les unités qui l'incluent, directement ou via `calculs.hpp`.

Le projet n'a pas été compilé dans cette session. Les commandes `nm`, `ldd`, `ar` et `LD_LIBRARY_PATH` ci-dessus sont spécifiques à Linux ; le code source reste portable.
