# Succube – Driver Publisher / Subscriber (V3)

Cette branche contient l’implémentation de la version 3 de **Succube**, un **driver caractère Linux** mettant en œuvre un mécanisme **Publisher / Subscriber** basé sur une **file FIFO de messages**, ainsi que des tests unitaires et un exemple d’utilisation en espace utilisateur.

La version 3 s’inscrit dans la continuité de la version 2, en conservant une implémentation entièrement en espace noyau et une interface exposée via des fichiers de périphérique `/dev/succubeX`. Elle étend toutefois le modèle *sampling* précédent en introduisant une **gestion FIFO**, permettant la conservation et la livraison séquentielle des messages à chaque subscriber.

Chaque message publié est stocké dans une file noyau jusqu’à ce qu’il ait été lu par l’ensemble des subscribers inscrits, garantissant ainsi une lecture ordonnée et indépendante pour chacun d’eux, tout en maintenant les mécanismes de configuration dynamique introduits via `ioctl()`.

---

## 1. Organisation du code

L’arborescence du dépôt est organisée comme suit :

```
.
├── doc/
│   ├── images/                     # Images pour la documentation (architecture, structures, ioctl)
│   ├── tests/                      # Documents de test (plans, matrices si présents)
│   │   ├── Matrice_test_V3.xlsx
│   │   └── Plan_de_Test_V3.xlsx
│   └── doc.md                      # Documentation détaillée (API, architecture, schémas)
│
├── src/
│   ├── pubsub_driver.c             # Implémentation du driver kernel Succube V3
│   └── Makefile                    # Makefile dédié à la compilation du module kernel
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
├── example.c                       # Exemple simple d’utilisation du driver
├── Makefile                        # Compilation du module, tests et exécution
└── README.md                       # Présentation générale du projet (ce fichier)
```

---

## 2. Compilation et exécution

Le projet utilise **gcc**, l’infrastructure de build du noyau Linux et un **Makefile** unique pour compiler le module kernel, exécuter les tests unitaires et lancer un exemple utilisateur.

### Compilation et chargement du module

Pour compiler le module kernel :

```bash
make
```

Pour charger le module dans le noyau (droits administrateur requis) :

```bash
make install
```

Cette commande :
- compile le module kernel,
- insère le module dans le noyau,
- crée les fichiers de périphérique `/dev/succubeX`.

### Compilation et exécution des tests

Pour compiler le module et lancer l’ensemble des tests unitaires :

```bash
make test
```

Cette commande :
- compile et charge le module kernel,
- compile les tests utilisateurs,
- lie l’exécutable de test,
- exécute automatiquement les tests via Unity.

### Compilation et exécution de l’exemple

Pour compiler et exécuter l’exemple fourni :

```bash
make example
```

Cette commande :
- compile le module kernel,
- charge le module,
- compile le fichier `example.c`,
- exécute l’exemple illustrant une séquence simple Publisher / Subscriber.

### Nettoyage

Pour supprimer tous les fichiers générés et décharger le module :

```bash
make clean
```

---

## 3. Exemple d'utilisation

Le fichier `example.c` illustre une utilisation simple du driver Succube :

- création logique d’une catégorie via `/dev/succubeX`,
- ouverture d’un publisher,
- ouverture d’un subscriber,
- écriture d’un message,
- lecture du message,
- fermeture des descripteurs.

---

Pour une description complète de l’architecture, de l’API, des états internes et des choix de conception, se référer au fichier **`doc/doc.md`**.
