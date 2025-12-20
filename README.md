# Succube – Bibliothèque Publisher / Subscriber (V1)

Cette branche contient l’implémentation de la version 1 de **Succube**, une bibliothèque logicielle mettant en œuvre un mécanisme **Publisher / Subscriber** en mode *sampling*, ainsi que des tests unitaires et un exemple d’utilisation.

---

## 1. Organisation du code

L’arborescence du dépôt est organisée comme suit :

```
.
├── doc/
│   ├── images/                     # Images pour la doc
│   ├── tests/
│   │   ├── Matrice_test_V1.xlsx
│   │   └── Plan_de_Test_V1.xlsx
│   └── doc.md                      # Documentation détaillée (API, architecture, schémas)
│
├── include/
│   ├── utils.h
│   └── pubsub.h                    # Interface publique de la bibliothèque
│
├── src/
│   ├── pubsub.c                    # Implémentation de l’API (open, read, write, close)
│   ├── categories.c                # Gestion des catégories (canaux)
│   └── fdtable.c                   # Gestion de la table des descripteurs
│
├── tests/
│   ├── unity/                      # Framework de test Unity
│   ├── test_open.c
│   ├── test_write.c
│   ├── test_read.c
│   ├── test_sequence.c
│   ├── test_close.c
│   ├── test_ioctl.c
│   └── test_main.c                 # Lanceur des tests
│
├── example.c                       # Exemple simple d’utilisation de la bibliothèque
├── Makefile                        # Compilation, tests et exécution
└── README.md                       # Présentation générale du projet (ce fichier)
```

---

## 2. Compilation et exécution

Le projet utilise **gcc** et un **Makefile** unique pour compiler la bibliothèque, exécuter les tests unitaires et lancer un exemple utilisateur.

### Compilation et exécution des tests

Pour compiler la bibliothèque et lancer l’ensemble des tests unitaires :

```bash
make test
```

Cette commande :
- compile les fichiers sources de la bibliothèque,
- compile les tests,
- lie l’exécutable de test,
- exécute automatiquement les tests via Unity.

### Compilation et exécution de l’exemple

Pour compiler et exécuter l’exemple fourni :

```bash
make example
```

Cette commande :
- compile la bibliothèque,
- compile le fichier `example.c`,
- exécute l’exemple illustrant une séquence simple Publisher / Subscriber.

### Nettoyage

Pour supprimer tous les fichiers générés :

```bash
make clean
```

---

## 3. Exemple d'utilisation

Le fichier `example.c` illustre une utilisation simple de la bibliothèque Succube :

- création d’une catégorie,
- ouverture d’un publisher,
- ouverture d’un subscriber,
- écriture d’un message,
- lecture du message,
- fermeture des descripteurs.


---

Pour une description complète de l’architecture, de l’API et des choix de conception, se référer au fichier **`doc/doc.md`**.
