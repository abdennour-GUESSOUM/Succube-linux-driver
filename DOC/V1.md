# TODO:
- Les contraintes sur fd dans write et read et close
- Mettre p_option de open en paragraphe
- Tabulation
- Relire les ernnos
- Remplir compilation et execution

# Succube – Version 1
## Bibliothèque Publisher / Subscriber (mode sampling)

## 1. DESCRIPTION

La version 1 de Succube implémente un mécanisme Publisher / Subscriber sous
la forme d’une bibliothèque logicielle. Elle permet à un publisher unique
et à plusieurs subscribers (jusqu’à 4) d’échanger des messages via une
catégorie.

Le mécanisme repose sur un mode sampling : seule la dernière valeur écrite
est mémorisée.

## 2. Structures de données

### Canal (category_t)

Le canal est représenté par un tableau de structure `category_t` contenant :

- le nom de la catégorie
- le dernier message écrit
- la taille du message
- le descripteur du publisher
- les descripteurs des subscribers
- l’état de lecture de chaque subscriber

### Table des descripteurs

Les descripteurs retournés par `open()` sont gérés par une table interne
associant un FD à une catégorie.

## 3. API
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
    Crée une nouvelle catégorie et ouvre un descripteur en tant que publisher.

    1.  vérifie que la catégorie n’existe pas déjà
    2.  crée une nouvelle structure `category_t`
    3.  alloue un descripteur associé au publisher
    4.  initialise le champ `publisher_fd`

*   **O_WRONLY**
    Ouvre une catégorie existante en tant que publisher.

    1.  vérifie que la catégorie existe
    2.  vérifie qu’aucun publisher n’est déjà associé
    3.  alloue un nouveau descripteur
    4.  associe ce descripteur comme `publisher_fd`

*   **O_RDONLY**
    Ouvre une catégorie existante en tant que subscriber.
    1.  vérifie que la catégorie existe
    2.  vérifie que le nombre maximal de subscribers n’est pas atteint
    3.  alloue un nouveau descripteur
    4.  enregistre ce descripteur dans le tableau des `subscribers`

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

#### NOTES
*   Une catégorie ne peut avoir qu’un seul publisher.
*   Les subscribers sont limités à 4 par catégorie.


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

**p_message**
Pointeur vers le message à écrire dans la catégorie.

Contraintes :
*   ne doit pas être NULL
*   ne doit pas contenir de caractère `\0` 
*   la taille réelle du message doit correspondre exactement à p_size

**p_size**
Taille du message à écrire, exprimée en octets.

Contraintes :
*   doit être strictement supérieure à 0
*   doit être inférieure ou égale à la taille maximale autorisée (1024)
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
*   Seul le publisher d’une catégorie est autorisé à écrire.
*   L’écriture d’un message remplace systématiquement le message précédent et l’état de lecture de tous les subscribers est réinitialisé.
*   Les subscribers peuvent perdre des messages si le publisher écrit plus rapidement qu’ils ne lisent (mode sampling).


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

**p_message**
Pointeur vers un buffer fourni par l’appelant dans lequel le message sera copié.

Contraintes :
*   ne doit pas être NULL
*   le buffer doit être suffisamment grand pour contenir le message

**p_size**
Taille demandée pour la lecture, exprimée en octets.

Contraintes :
*   doit être strictement supérieure à 0
*   doit être inférieure ou égale à la taille maximale autorisée (1024)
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
*   Seuls les subscribers peuvent appeler read().
*   Un message ne peut être lu qu'une seule fois par subscriber.
*   L'appel à read() est non bloquant : en absence de message, une erreur est immédiatement retournée.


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


## 4. ORGANISATION DU CODE

- `pubsub.c` : implémentation de l’API
- `categories.c` : gestion des catégories
- `fdtable.c` : gestion des descripteurs

## 5. Compilation et execution

A remplir


## 6. EXEMPLE d'utilisation

```c
int fd_pub = open("chat", O_CREAT, 0644);
write(fd_pub, "Hello", 5);

int fd_sub = open("chat", O_RDONLY, 0);
char buf[8];
read(fd_sub, buf, 5);
```