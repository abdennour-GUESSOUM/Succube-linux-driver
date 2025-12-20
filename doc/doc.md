# Succube – Version 3: Driver Publisher / Subscriber avec FIFO

## Table des matières
1. [Description](#1-description)
2. [Architecture globale](#2-architecture-globale)
3. [Structures de données](#3-structures-de-données)
4. [File operations](#4-file-operations)
   - [OPEN](#open)
   - [WRITE](#write)
   - [READ](#read)
   - [CLOSE](#close)
   - [IOCTL](#ioctl)
5. [Conclusion](#5-conclusion)

---

## 1. DESCRIPTION

La version 3 de Succube étend la version 2 du driver Publisher / Subscriber en introduisant un **mécanisme FIFO** pour la gestion des messages. Contrairement aux versions précédentes basées sur un mode *sampling* (un seul message mémorisé), la version 3 conserve **l’ensemble des messages publiés** dans une file d’attente chaînée.

Chaque message publié est stocké dans une structure dédiée et inséré dans une FIFO propre à la catégorie. Chaque subscriber dispose de son propre pointeur de lecture, garantissant une **lecture séquentielle et ordonnée** des messages, sans perte tant que le subscriber reste abonné.

Le mécanisme reste implémenté sous la forme d’un **driver caractère Linux**, accessible via les fichiers `/dev/succubeX`.

---

## 2. Architecture globale

L’architecture globale de Succube V3 est identique à celle de la version 2 (voir **`doc/doc.md`** dans la branche **V2**).

---

## 3. Structures de données

Les structures de données de Succube V3 reposent sur une organisation orientée
FIFO permettant la conservation et la lecture séquentielle des messages. La
figure suivante présente l’ensemble des structures internes utilisées par le
driver, incluant la catégorie, les messages et les subscribers.

<p align="center">
  <img src="./images/struc_categorie_V3.png" alt="Structures de données Succube V3">
</p>

### Catégorie (struct ps_category)

La structure `ps_category` représente un canal de communication Pub/Sub. Elle
centralise les paramètres de configuration, la file FIFO de messages ainsi que
les informations relatives aux publishers et aux subscribers.

### Message (struct ps_msg)

La structure `ps_msg` représente un message individuel stocké dans la FIFO. Elle
contient les données du message, sa taille et les informations nécessaires à la
gestion de sa durée de vie.

### Subscriber (struct ps_sub)

La structure `ps_sub` permet de représenter l’état d’un subscriber et de suivre
sa position de lecture au sein de la FIFO.

---

## 4. File operations
Cette section ne détaille que les différences et les évolutions introduites par rapport aux versions précédentes de Succube. Les comportements inchangés ne sont pas redécrits afin d’éviter toute redondance.

### OPEN

#### NOM
**ps_open** — ouverture et initialisation d’une catégorie Pub/Sub FIFO

#### DESCRIPTION

L’appel à `open()` permet d’accéder à une catégorie identifiée par le minor du fichier `/dev/succubeX`. Selon les flags fournis, l’appelant peut créer une catégorie (`O_CREAT`), s’enregistrer comme publisher (`O_WRONLY`) ou comme subscriber (`O_RDONLY`).
Lorsqu’un nouveau subscriber est enregistré, il est positionné à la fin de la file FIFO et ne peut pas lire les messages publiés avant son abonnement.


Lors de la création, la catégorie est initialisée dans l’état `CAT_CONFIGURING`, la FIFO est créée et les structures internes sont allouées.

---

### WRITE

#### NOM
**ps_write** — publication d’un message dans la FIFO

#### DESCRIPTION

La fonction `write()` permet à un publisher d’insérer un nouveau message dans la FIFO de la catégorie. Chaque message est copié depuis l’espace utilisateur, encapsulé dans une structure `ps_msg`, puis ajouté en fin de file.

Chaque subscriber actif reçoit une référence vers ce message, garantissant une lecture ordonnée et indépendante pour chaque subscriber.

---

### READ

#### NOM
**ps_read** — lecture séquentielle d’un message FIFO

#### DESCRIPTION

La fonction `read()` permet à un subscriber de lire le prochain message disponible dans la FIFO. La lecture est strictement ordonnée et chaque message ne peut être lu qu’une seule fois par subscriber.

Lorsqu’un message a été lu par l’ensemble des subscribers, il est automatiquement retiré de la FIFO et libéré.

---

### CLOSE

#### NOM
**ps_close** — fermeture d’une connexion Pub/Sub FIFO

#### DESCRIPTION

La fonction `close()` supprime le publisher ou le subscriber de la catégorie. Lors de la fermeture d’un subscriber, la dette de lecture est mise à jour et les messages devenus inutiles sont libérés.

---

### IOCTL

#### NOM
**ps_ioctl** — configuration dynamique d’une catégorie FIFO

#### DESCRIPTION

La fonction `ioctl()` comme pour la V2 permet de configurer dynamiquement les paramètres d’une catégorie avant son activation. Elle est strictement limitée à l’état `CAT_CONFIGURING`.

---

## 5. Conclusion

L’ensemble des exigences respectées dans la version 2 est également respecté dans cette implémentation. La version 3 étend ces fonctionnalités en introduisant les nouvelles exigences liées au mécanisme FIFO.
