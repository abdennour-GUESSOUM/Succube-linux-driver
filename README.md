# Succube – Publisher / Subscriber

## Introduction

Succube est un projet logiciel implémentant un mécanisme de communication **Publisher / Subscriber** permettant à des processus de communiquer de manière asynchrone à travers des canaux appelés *catégories*.

Le projet est développé de manière incrémentale à travers plusieurs versions successives, chacune enrichissant les fonctionnalités et le niveau d’intégration système, depuis une bibliothèque en espace utilisateur jusqu’à un driver noyau.

## Le modèle Publisher / Subscriber

Le modèle Publisher / Subscriber repose sur trois entités principales :

- **Publisher** : entité produisant des messages,
- **Subscriber** : entité consommant des messages,
- **Canal** : intermédiaire chargé de mémoriser et de fournir les messages.

Les publishers et les subscribers sont découplés et communiquent exclusivement via le canal, sans dépendance directe entre producteurs et consommateurs.

## Organisation du projet

Le projet Succube est organisé sous forme de **branches**, chacune correspondant à une version majeure du système :

- **Version 1** — Bibliothèque logicielle en espace utilisateur (mode sampling)  
  Implémentation d’un mécanisme Pub/Sub simple basé sur des descripteurs logiques.  
  → Voir la documentation dans la branche **V1**.

- **Version 2** — Driver caractère Linux configurable  
  Migration du mécanisme vers le noyau Linux avec support de `open`, `read`, `write`, `close` et `ioctl` pour la configuration dynamique des catégories.  
  → Voir la documentation dans la branche **V2**.

- **Version 3** — Driver caractère avancé avec FIFO  
  Extension du driver noyau avec une file FIFO de messages, permettant à chaque subscriber de consommer l’ensemble des messages publiés depuis son abonnement.  
  → Voir la documentation dans la branche **V3**.

Chaque branche contient :
- une documentation détaillée (`doc/doc.md`),
- le code source correspondant à la version,
- un Makefile,
- des tests unitaires et un exemple d’utilisation.

