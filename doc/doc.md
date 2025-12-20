# Succube – Version 1:  Bibliothèque Publisher / Subscriber (mode sampling)

## Table des matières
1. [Description](#1-description)
2. [Architecture globale](#2-architecture-globale)
3. [Structures de données](#3-structures-de-données)
4. [API](#4-api)
   - [OPEN](#open)
   - [WRITE](#write)
   - [READ](#read)
   - [CLOSE](#close)
   - [IOCTL](#ioctl)
5. [Conclusion](#5-conclusion)

## 1. DESCRIPTION

La version 1 de Succube implémente un mécanisme Publisher / Subscriber sous
la forme d’une bibliothèque logicielle. Elle permet à un publisher unique
et à plusieurs subscribers (jusqu’à 4) d’échanger des messages via une
catégorie.

Le mécanisme repose sur un mode sampling : seule la dernière valeur écrite
est mémorisée.

## 2. Architecture globale

La figure suivante présente l’architecture générale de la bibliothèque
Succube V1, mettant en évidence les interactions entre les processus
utilisateurs, l’API Pub/Sub et les structures internes.

<p align="center">
  <img src="./images/Architecture global.png" alt="Architecture globale Succube V1">
</p>

## 3. Structures de données

### Canal (category_t)

Le canal est représenté par un tableau de structure `category_t` comme le montre la figure suivante :

<p align="center">
  <img src="./images/struc_categorie.png" alt="Structures de données Succube V1">
</p>
### Table des descripteurs

Les descripteurs retournés par `open()` sont gérés par une table interne
associant un FD à une catégorie.



## 4. API
### OPEN

#### NOM

 **open** — création et ouverture d’une catégorie Publisher / Subscriber

---

#### SYNOPSIS
```c
#include "pubsub.h"

int open(char *p_categorie, int p_options, int p_mode);
```
#### DESCRIPTION
La fonction open() permet de créer ou d’ouvrir une catégorie utilisée comme canal de communication dans le mécanisme Publisher / Subscriber de la version 1 de Succube.

Selon la valeur du paramètre p_options, l’appelant devient :
*   publisher de la catégorie
*   ou subscriber de la catégorie

#### PARAMÈTRES
**p_categorie**
Chaîne de caractères représentant le nom de la catégorie.

Contraintes :
*   ne doit pas être NULL
*   ne doit pas être vide
*   sa longueur doit être strictement inférieure à la taille maximale autorisée (64)

**p_options**

Mode d’ouverture de la catégorie. Une seule des valeurs suivantes est autorisée :

*   **O_CREAT**
L’option O_CREAT permet de créer une nouvelle catégorie et d’ouvrir un descripteur en tant que publisher. Lors de cet appel, la fonction vérifie d’abord que la catégorie n’existe pas déjà. Si ce n’est pas le cas, une nouvelle structure category_t est créée, un descripteur est alloué au publisher, puis ce descripteur est enregistré dans le champ publisher_fd de la catégorie nouvellement créée.
*   **O_WRONLY**
L’option O_WRONLY permet d’ouvrir une catégorie existante en tant que publisher. La fonction vérifie que la catégorie demandée existe et qu’aucun publisher n’y est déjà associé. Si ces conditions sont satisfaites, un nouveau descripteur est alloué et associé comme publisher_fd de la catégorie.
*   **O_RDONLY**
L’option O_RDONLY permet d’ouvrir une catégorie existante en tant que subscriber. La fonction commence par vérifier que la catégorie existe et que le nombre maximal de subscribers n’est pas atteint. Un nouveau descripteur est ensuite alloué et enregistré dans le tableau des subscribers de la catégorie, permettant ainsi au processus appelant de recevoir les messages publiés.

Toute combinaison d’options ou toute valeur non supportée entraîne une erreur.

**p_mode**

Permissions associées à la catégorie lors de sa création.

Ce paramètre est transmis lors de la création (`O_CREAT`) mais n’est pas exploité fonctionnellement dans la version 1.

#### VALEUR DE RETOUR
**En cas de succès :**
Retourne un descripteur de fichier non négatif associé à la catégorie.

**En cas d’erreur :**
Retourne -1 et positionne la variable globale errno.

#### ERREURS
La fonction open() peut échouer et positionner errno avec l’une des valeurs suivantes :
*   **EINVAL**
    *   paramètre invalide
    *   option non supportée
    *   nom de catégorie invalide
*   **ENAMETOOLONG**
    *   nom de catégorie long (supérieur à 64)
*   **EEXIST**
    La catégorie existe déjà lors d’un appel avec O_CREAT.
*   **ENOENT**
    La catégorie n’existe pas lors d’un appel avec O_RDONLY ou O_WRONLY.
*   **EBUSY**
    Un publisher est déjà associé à la catégorie.
*   **EUSERS**
    Le nombre maximal de subscribers (4) est atteint.
*   **EMFILE**
    La table interne des descripteurs est pleine.
   
<p align="center">
  <img src="./images/open_v1.png" alt="Open Succube V1">
</p>
---
### WRITE

#### NOM

**write** — écriture d’un message par le publisher dans une catégorie

---

#### SYNOPSIS
```c
#include "pubsub.h"

int write(int p_fd, char *p_message, int p_size);
```

#### DESCRIPTION
La fonction write() permet au publisher d’écrire un message dans la catégorie associée au descripteur p_fd.

Le service est orienté message : chaque appel à write() écrit un message complet dans le canal. Le mécanisme est de type sampling : seule la dernière valeur écrite est mémorisée dans la catégorie, écrasant toute valeur précédente.


#### PARAMÈTRES
**p_fd**
Descripteur de fichier logique retourné par open() lors de l’ouverture de la catégorie en tant que publisher.

Contraintes :
* doit être existant
* doit être celui d'un publihser

**p_message**
Pointeur vers le message à écrire dans la catégorie.

Contraintes :
*   ne doit pas être NULL
*   doit contenir de caractère `\0` 
*   la taille réelle du message doit correspondre exactement à p_size

**p_size**
Taille du message à écrire, exprimée en octets.

Contraintes :
*   doit être strictement supérieure à 0
*   doit être inférieure ou égale à la taille maximale autorisée (1023)
*   doit être égale à la taille réelle du message

#### VALEUR DE RETOUR
**En cas de succès :**
Retourne le nombre d’octets effectivement écrits dans la catégorie (correspondant à la taille du message).

**En cas d'erreur :**
Retourne -1 et positionne la variable globale errno.

#### ERREURS
La fonction write() peut échouer et positionner errno avec l’une des valeurs suivantes :
*   **EBADF**
    *   le descripteur p_fd est invalide
    *   le descripteur ne correspond pas à un publisher
*   **EINVAL**
    *   p_message est NULL
    *   p_size est inférieur à 1
    *   p_size est supérieur à la taille maximale autorisée
    *   p_size ne correspond pas à la taille réelle du message

#### NOTES
*   L’écriture d’un message remplace systématiquement le message précédent et l’état de lecture de tous les subscribers est réinitialisé.
*   Les subscribers peuvent perdre des messages si le publisher écrit plus rapidement qu’ils ne lisent (mode sampling).

<p align="center">
  <img src="./images/write_v1.png" alt="Write Succube V1">
</p>

---
### READ

#### NOM

**read** — lecture d’un message par un subscriber depuis une catégorie

---

#### SYNOPSIS
```c
#include "pubsub.h"

int read(int p_fd, char *p_message, int p_size);
```

#### DESCRIPTION
La fonction read() permet à un subscriber de lire le dernier message disponible dans la catégorie associée au descripteur p_fd.

Le service est orienté message : chaque appel à read() permet de lire un message complet. Le mécanisme repose sur un mode sampling : seule la dernière valeur écrite par le publisher est disponible.

Chaque subscriber ne peut lire qu’une seule fois un message donné. Toute tentative de lecture multiple du même message est rejetée.

#### PARAMÈTRES
**p_fd**
Descripteur de fichier logique retourné par open() lors de l’ouverture de la catégorie en tant que subscriber.

Contraintes :
* doit être existant
* doit être celui d'un subscriber

**p_message**
Pointeur vers un buffer fourni par l’appelant dans lequel le message sera copié.

Contraintes :
*   ne doit pas être NULL
*   le buffer doit être suffisamment grand pour contenir le message

**p_size**
Taille demandée pour la lecture, exprimée en octets.

Contraintes :
*   doit être strictement supérieure à 0
*   doit être inférieure ou égale à la taille maximale autorisée (1023)
*   doit être exactement égale à la taille effective du message stocké

#### VALEUR DE RETOUR
**En cas de succès :**
Retourne le nombre d'octets effectivement lus depuis la catégorie (correspondant à la taille du message).

**En cas d'erreur :**
Retourne -1 et positionne la variable globale errno.

#### ERREURS
La fonction read() peut échouer et positionner errno avec l'une des valeurs suivantes :
*   **EBADF**
    *   le descripteur p_fd est invalide
    *   le descripteur ne correspond pas à un subscriber
*   **EINVAL**
    *   p_message est NULL
    *   p_size est inférieur à 1
    *   p_size est supérieur à la taille maximale autorisée
    *   p_size est différent de la taille effective du message
*   **ENOMSG**
    aucun message n'est disponible dans la catégorie
*   **EAGAIN**
    le subscriber a déjà lu le message courant

#### NOTES
*   Un message ne peut être lu qu'une seule fois par subscriber.
*   L'appel à read() est non bloquant : en absence de message, une erreur est immédiatement retournée.

<p align="center">
  <img src="./images/read_v1.png" alt="Read Succube V1">
</p>

---
### CLOSE

#### NOM

**close** — fermeture d’un descripteur Publisher / Subscriber

---

#### SYNOPSIS
```c
#include "pubsub.h"

int close(int p_fd);
```

#### DESCRIPTION
La fonction close() permet de terminer la communication associée à un descripteur de fichier logique p_fd.

Selon le rôle associé au descripteur, l’appel à close() :
*   libère le rôle de publisher de la catégorie,
*   ou supprime un subscriber de la catégorie.

Le descripteur est ensuite libéré de la table interne des descripteurs et devient invalide.


#### PARAMÈTRES
**p_fd**
Descripteur de fichier logique retourné par un appel réussi à open().

Contraintes :
* doit être existant

#### VALEUR DE RETOUR
**En cas de succès :**
Retourne 0.

**En cas d'erreur :**
Retourne -1 et positionne la variable globale errno.

#### ERREURS
La fonction close() peut échouer et positionner errno avec l'une des valeurs suivantes :
*   **EBADF**
    *   le descripteur p_fd est invalide

#### NOTES
*   Un appel à close() invalide définitivement le descripteur.
*   Après fermeture du publisher, la catégorie reste accessible.


<p align="center">
  <img src="./images/close_v1.png" alt="Close Succube V1">
</p>

---
### IOCTL

#### NOM

**ioctl** — opération de contrôle (non implémentée en version 1)

---

#### SYNOPSIS
```c
#include "pubsub.h"

int ioctl(int p_fd, int p_request, int p_options);
```

#### DESCRIPTION
La fonction ioctl() est documentée et implementée dans la version 2 et 3.

#### PARAMÈTRES
**p_fd**
Descripteur de fichier logique (ignoré).

**p_request**
Code de requête ioctl (ignoré).

**p_options**
Options associées à la requête (ignorées).

#### VALEUR DE RETOUR
Retourne systématiquement -1 et positionne errno.

#### ERREURS
La fonction ioctl() positionne systématiquement :
*   **ENOSYS** – opération non implémentée




## 5. Conclusion
Toutes les exigences ont été respectées à l’exception de V1-E21, qui est contradictoire avec V1-E18. En effet, V1-E21 autorise read() à retourner le nombre d’octets effectivement lus dans la limite de la taille du message, tandis que V1-E18 impose un échec de l’appel lorsque p_size est différent de la taille effective du message. Pour la version 1, le choix retenu est de respecter V1-E18, afin de garantir une lecture strictement orientée message et d’éviter toute ambiguïté liée aux lectures partielles. Par ailleurs, conformément aux échanges avec le client, l’exigence V1-E4 relative à la gestion des permissions n’est pas prise en compte dans cette version.