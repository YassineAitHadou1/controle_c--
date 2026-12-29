# Gestion d'un réseau social (POO C++)

## Lancer le projet

Avec Docker :

```
docker compose up --build
```

Sans Docker (Mac ou Linux) :

```
g++ -std=c++17 -pthread src/*.cpp -o reseau
./reseau
```

Puis ouvrir http://localhost:8080. Arrêter avec Ctrl+C.

## Organisation

| Dossier | Contenu |
|---|---|
| `src/` | Le service C++ : les classes, `main.cpp` et le serveur |
| `web/` | Les pages HTML, CSS et JavaScript |
| `lib/httplib.h` | Bibliothèque externe [cpp-httplib](https://github.com/yhirose/cpp-httplib) (serveur HTTP) |

## Classes

- `Affichable` : classe abstraite (`afficher` et `versJson`)
- `Publication` : hérite de `Affichable`
- `Utilisateur` : hérite de `Affichable`
- `UtilisateurPremium` : hérite de `Utilisateur`, avec une limite d'amis
- `ReseauSocial` : contient les vecteurs d'utilisateurs

## Adresses du service

| Méthode | Adresse | Paramètres |
|---|---|---|
| GET | `/api/utilisateurs` | |
| POST | `/api/utilisateurs` | `nom`, `type`, `maxAmis` |
| POST | `/api/amis` | `nom`, `ami` |
| POST | `/api/publications` | `nom`, `contenu`, `date` |

Les données sont dans des vecteurs, donc en mémoire : elles reviennent à l'état
de départ quand le programme redémarre.
