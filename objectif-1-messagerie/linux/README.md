# NGoma — Linux (Qt 6 / QML + TModeler C++)

Projet de départ Foundation. Module QML / package : `ai.tambo.foundation.ngoma`. Charte rouge (`#E0262D`, `qml/Theme.qml`).

## Prérequis
Qt 6.8+ (Core, Quick et QuickControls2), CMake 3.24+, un compilateur C++20 et Git.
Le module QML Qt Multimedia doit être installé pour lancer l’application et lire les vidéos.
Au lancement, Qt 6.5+ demande `libxcb-cursor0` (Ubuntu/WSL : `sudo apt install libxcb-cursor0`).

## Construire et lancer
```
cmake -S . -B build -DCMAKE_PREFIX_PATH=<chemin Qt>
cmake --build build
./build/appNGoma
```
FetchContent récupère la révision de TModeler C++ fixée dans `CMakeLists.txt` et aligne les en-têtes sur le binaire Linux pour la lecture des modèles.

## Écrans (de quoi réaliser le Module 1 SI)
Barre d'onglets à gauche : **Messages**, **Vidéos**, **Personnes**, **Profil**.
1. **Gestion des utilisateurs** : inscription / connexion, **Personnes** (liste, recherche, profil d'une personne, écrire un message), **Profil** (modifier son nom et sa description, voir ses vidéos, se déconnecter, supprimer son compte).
2. **Conversations et messages** : liste des conversations (recherche, filtres, épingler, sourdine, archiver), conversation (envoi, réponse, modification, suppression, réactions).
3. **Publications et interactions** dans le fil **Vidéos** et les profils. On peut publier une photo, une vidéo ou une légende seule, lire les vidéos, modifier ses légendes, supprimer ses publications, aimer et commenter. L’onglet « Mes vidéos » affiche les publications de l’auteur connecté.

## Mocks (niveau ui-bridge-TModeler)
`qml/MockBridge.qml` simule encore le compte et la messagerie. Le pont `Publications` charge et enregistre les données du fil dans TModeler. Sa propriété `currentUserId` reçoit la clé TModeler de l’utilisateur connecté.

## Publications et interactions (F1-12, partie 2)

- Une `Publication` référence son auteur dans le modèle partagé `Utilisateur`. Elle contient une légende, une date et éventuellement un média.
- Un `Commentaire` référence une publication et un auteur. Une réponse référence aussi le commentaire parent. Si l’auteur supprime un commentaire qui a des réponses, le texte est effacé et les réponses restent consultables.
- Une `MentionJaime` relie un auteur à une publication ou à l’un de ses commentaires. Chaque auteur peut aimer une cible une seule fois et retirer sa réaction.

Le pont C++ vérifie que l’utilisateur connecté est l’auteur avant de modifier ou de supprimer une publication, un commentaire ou une réponse. Les médias sont copiés dans le dossier `medias` de l’application, configuré dans TModeler. La base conserve leur nom et leur type. Quand une publication est supprimée, ses commentaires, réactions et son fichier sont supprimés.

Pour essayer avec l’authentification de démonstration, ouvre une session avec un premier identifiant et publie dans **Vidéos**. Ouvre ensuite une session avec un identifiant différent pour lire la publication, l’aimer et y répondre. En revenant avec le premier identifiant, tu retrouves la publication dans **Mes vidéos**.

## Tester les publications

Avec Qt Test installé, lance les commandes suivantes depuis le dossier Linux.

```sh
cmake -S . -B build -DBUILD_TESTING=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build --target test_publications
ctest --test-dir build --output-on-failure
```

Les tests utilisent une base temporaire. Ils vérifient le refus des identifiants vides, les droits de deux auteurs, la conservation des réponses et la suppression des interactions liées à une publication.

## TModeler
- Les modèles et `initTModeler()` se trouvent dans `src/models.h` et `src/models.cpp`.
- Les ViewModels de la messagerie dans `src/viewmodels.hpp` sont enregistrés dans `main.cpp` et disponibles via `import models 1.0`.
- `NGOMA_DB_VERSION` : l'incrémenter repart d'une base vide.
