# Nucleus Engine

Nucleus Engine est un moteur C++ modulaire conçu pour être :

* Scalable
* Extensible
* Facile à utiliser
* Structuré pour l’apprentissage
* Architecturé pour évoluer

Il repose sur un noyau central : `NucleusObject`, qui unifie l’identité runtime, la réflexion et la sérialisation.

L’objectif n’est pas de masquer la complexité.
L’objectif est de l’organiser intelligemment.

---

# Vision

Nucleus Engine adopte une architecture :

* Modulaire et découplée
* Orientée systèmes
* Basée sur un noyau unifié
* Pensée pour évoluer sans dette technique

Le moteur est conçu pour évoluer vers :

* ECS complet
* Hot reload
* Plugin system
* Scripting
* Outils éditeur
* Séparation multi-DLL

---

# Architecture

```
Engine/
 ├── Defines/
 │    └── EngineExports.h
 └── Source/
      ├── Core/
      │    ├── NucleusObject/
      │    └── EngineCore/
      ├── Modules/
      │    ├── Renderer/
      │    ├── Physics/
      │    ├── Audio/
Runtime/
 └── Launcher/
```

## NucleusObject

Classe racine du moteur.

Elle fournit :

* Identité unique
* Nom runtime
* Base pour la réflexion
* Base pour la sérialisation
* Introspection

Toute classe intégrée à l’écosystème moteur doit hériter (directement ou indirectement) de `NucleusObject`.

---

# Conventions de nommage

La cohérence est obligatoire.
Le nommage reflète la nature et le rôle des types.

---

## Membres de classe

Préfixe :

```
m_
```

Exemple :

```cpp
int m_health;
float m_deltaTime;
std::unique_ptr<Renderer> m_renderer;
```

---

## Classes dérivant directement de NucleusObject

Préfixe :

```
NO_
```

Ces classes constituent les briques fondamentales du moteur.

Exemple :

```cpp
class NO_Actor : public NucleusObject;
class NO_Component : public NucleusObject;
```

---

## Entités instanciables

Préfixe :

```
E_
```

Objets runtime manipulables dans une scène.

Exemple :

```cpp
class E_Player;
class E_Camera;
class E_Light;
```

---

## Composants

Préfixe recommandé :

```
C_
```

Exemple :

```cpp
class C_Transform;
class C_MeshRenderer;
class C_Rigidbody;
```

---

## Systèmes

Préfixe recommandé :

```
S_
```

Exemple :

```cpp
class S_Renderer;
class S_Physics;
class S_Input;
```

---

# Export DLL

Toutes les classes publiques exposées par le moteur utilisent :

```
NUCLEUS_ENGINE_API
```

La macro est définie dans :

```
Engine/Defines/EngineExports.h
```

Elle gère automatiquement :

* `__declspec(dllexport)` lors du build de la DLL
* `__declspec(dllimport)` lors de son utilisation

---

# Cycle moteur

Le moteur est orchestré par `NucleusEngine`.

Cycle principal :

```cpp
Initialization();
Update();
Render();
Shutdown();
```

À terme :

* Gestion du deltaTime
* Dispatch d’événements
* Tick des systèmes
* Synchronisation multi-thread
* Gestion propre du lifecycle

---

# Principes techniques

* Zéro dépendance inutile
* Architecture explicite
* Modules découplables
* Lisibilité avant optimisation
* Cohérence avant complexité
* Refactor continu

---

# Roadmap

* [ ] Système de réflexion complet
* [ ] Sérialisation JSON / binaire
* [ ] Math lib
* [ ] NucleusSTL
* [ ] Interface renderer

---

# Build

Configuration :

```bash
cmake -S . -B build
```

Compilation :

```bash
cmake --build build --config Debug
```

---

# Philosophie

Nucleus Engine ne cherche pas à cacher le fonctionnement interne.

Il est conçu pour :

* Être compris
* Être maîtrisé
* Être étendu
* Être refactorisé proprement

Chaque système doit être :

* Découplé
* Testable
* Remplaçable
* Évolutif

---

# Licence

À définir.

---

Nucleus Engine est une base structurée pour construire un moteur moderne, modulaire et évolutif.
