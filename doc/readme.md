# Succube – Publisher / Subscriber

## Introduction

Succube est un projet logiciel implémentant un mécanisme de communication
Publisher / Subscriber permettant à des processus de communiquer de manière
asynchrone à travers des canaux appelés catégories.

Le projet est développé de manière incrémentale à travers trois versions
successives, chacune enrichissant les fonctionnalités et le niveau
d’intégration système.

## Le modèle Publisher / Subscriber

Le modèle Publisher / Subscriber repose sur trois entités principales :

- **Publisher** : entité produisant des messages
- **Subscriber** : entité consommant des messages
- **Canal** : intermédiaire chargé de mémoriser et de fournir les messages

Les publishers et subscribers sont découplés et communiquent exclusivement
via le canal.

## Organisation du projet

Le projet Succube est décliné en trois versions :

- **Version 1** : bibliothèque logicielle, mode sampling  
  → [Documentation Version 1](V1.md)

- **Version 2** : pilote de périphérique Linux (publisher unique)  
  → [Documentation Version 2](V2.md)

- **Version 3** : pilote de périphérique avancé (extensions fonctionnelles)  
  → [Documentation Version 3](V3.md)
