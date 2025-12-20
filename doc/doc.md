# Succube – Version 2: Driver Publisher / Subscriber configurable (mode sampling)

## Table des matières
1. [Description](#1-description)
2. [Architecture globale](#2-architecture-globale)
3. [Structures de données](#3-structures-de-données)
4. [File oprerations](#4-file-oprerations)
   - [IOCTL](#ioctl)
   - [OPEN](#open)
   - [WRITE](#write)
   - [READ](#read)
   - [CLOSE](#close)
   - [IOCTL](#ioctl)
5. [Conclusion](#5-conclusion)

---

## 1. DESCRIPTION

La version 2 de Succube implémente un mécanisme Publisher / Subscriber sous la forme d’un **driver caractère Linux**. Contrairement à la version 1, qui était une bibliothèque en espace utilisateur, la version 2 fonctionne intégralement dans le noyau et expose une interface via des fichiers de périphérique `/dev/succubeX`.

Chaque catégorie de communication est associée à un **minor** du driver et peut être configurée dynamiquement avant son activation. Le mécanisme conserve un mode *sampling* : seule la dernière valeur écrite par un publisher est mémorisée.

---

## 2. Architecture globale

La figure suivante présente l’architecture générale de Succube V2 qui est structuré autour d’un module noyau reposant sur l’interface VFS de Linux. Les processus utilisateurs interagissent avec le driver à travers les appels systèmes standards (`open`, `read`, `write`, `close`, `ioctl`).

Le driver maintient une structure globale contenant l’ensemble des catégories, chacune étant associée à un minor spécifique. Les accès concurrents sont protégés par des mutex afin de garantir la cohérence des données.

<p align="center">
  <img src="./images/Architecture global_v2.png" alt="Architecture globale Succube V2">
</p>

---

## 3. Structures de données

### Catégorie (struct ps_category)

Chaque catégorie représente un canal de communication Pub/Sub et contient :

<p align="center">
  <img src="./images/struc_categorie_V2.png" alt="Structure categorie Succube V2">
</p>

### Périphérique (struct ps_device)

La structure `ps_device` regroupe :
- un `cdev` permettant l’enregistrement auprès du VFS,
- un tableau de catégories indexées par les minors.

---

## 4. File oprerations
Cette section ne détaille que les différences et les évolutions introduites par rapport à la version précédente de Succube. Les comportements inchangés ne sont pas redécrits afin d’éviter toute redondance.


### IOCTL

#### NOM

**ps_ioctl** — configuration dynamique d’une catégorie Publisher / Subscriber

---

#### DESCRIPTION
La fonction ioctl() permet de configurer dynamiquement une catégorie associée au descripteur p_fd. Elle est utilisée pour ajuster certains paramètres de fonctionnement de la catégorie avant son activation effective.

Une catégorie peut être dans l’un des états suivants :
- `CAT_UNUSED` : catégorie inexistante,
- `CAT_CONFIGURING` : catégorie créée et configurable via ioctl,
- `CAT_ACTIVE` : catégorie active, utilisée pour la communication.

L’appel à ioctl() est **strictement limité à l’état `CAT_CONFIGURING`**. Toute tentative d’utilisation lorsque la catégorie est dans l’état `CAT_ACTIVE` est rejetée. Le passage à l’état actif est déclenché lors du premier accès effectif à la catégorie, c’est‑à‑dire lors d’une opération de publication (`write()`) ou d’abonnement (`open()` en lecture/écriture).

La fonction ioctl() ne permet aucun échange de données. Elle est exclusivement dédiée à la configuration des paramètres internes du canal, tels que la taille maximale des messages ou le nombre maximal de publishers et de subscribers.

#### PARAMÈTRES
**p_fd**
Descripteur de fichier logique retourné par open() lors de l’ouverture de la catégorie.

Contraintes :
* doit être existant
* doit référencer une catégorie en cours de configuration

**p_request**
Code de requête ioctl indiquant le paramètre à modifier.

Valeurs supportées :
* `PS_MSGSIZE` : définir la taille maximale des messages
* `PS_NPUBLISHER` : définir le nombre maximal de publishers
* `PS_NSUBSCRIBER` : définir le nombre maximal de subscribers

**p_options**
Valeur associée à la requête ioctl.

Contraintes :
* doit être strictement supérieure à 0

#### VALEUR DE RETOUR
**En cas de succès :**
Retourne 0.

**En cas d’erreur :**
Retourne -1 et positionne la variable globale errno.

#### ERREURS
La fonction ioctl() peut échouer et positionner errno avec l’une des valeurs suivantes :
* **EBADF**
  * le descripteur p_fd est invalide
* **EPERM**
  * la catégorie n’est plus dans l’état CONFIGURING
* **EINVAL**
  * p_request invalide ou non supporté
  * p_options inférieur ou égal à 0
* **ENOMEM**
  * échec d’allocation mémoire lors de la reconfiguration

---

## OPEN

### NOM
**ps_open** — ouverture et configuration d’une catégorie Pub/Sub

### DESCRIPTION

L’appel à `open()` permet d’accéder à une catégorie identifiée par le minor du fichier `/dev/succubeX`. Selon les flags fournis, l’appelant peut :

- créer logiquement une catégorie (`O_CREAT`) et l’initialiser dans un état configurable (`CAT_CONFIGURING`), permettant l’utilisation ultérieure de `ioctl()`,
- s’enregistrer comme publisher (`O_WRONLY`) ; si c’est le premier à le faire, l’état passe de `CAT_CONFIGURING` à `CAT_ACTIVE`,
- s’enregistrer comme subscriber (`O_RDONLY`) ; si c’est le premier à le faire, l’état passe également de `CAT_CONFIGURING` à `CAT_ACTIVE`.

Contrairement à la version 1, l’exigence **V1-E6** est **partiellement respectée**. En effet, en utilisant les constantes définies dans `<fcntl.h>`, certaines combinaisons de flags ne peuvent pas être rejetées strictement en raison de leur représentation binaire :

- `(O_CREAT | O_RDONLY)` est équivalent à `O_CREAT`,
- `(O_RDONLY | O_WRONLY)` est équivalent à `O_WRONLY`.

Par ailleurs, la combinaison `(O_CREAT | O_WRONLY)` est volontairement autorisée afin de permettre au premier publisher de créer la catégorie et de pouvoir écrire avec `write()` sans devoir effectuer un nouvel `open()` avec `O_WRONLY`.  
L’appel à `open()` de la libc avec `O_CREAT` seul ne permet pas d’effectuer une écriture directe ; or, le choix de conception de la version 1, qui doit être respecté dans cette version, vise à garantir que le créateur de la catégorie puisse publier sans ouverture supplémentaire.

Enfin, la combinaison `(O_CREAT | O_WRONLY | O_RDONLY)` est interprétée comme `(O_CREAT | O_WRONLY)`, le flag `O_RDONLY` n’ajoutant aucun bit supplémentaire dans cette configuration. Elle produit donc le même comportement.

### ERREURS

- `EINVAL` : flags invalides ou non supportés  
- `ENODEV` : minor invalide ou périphérique inexistant  
- `ENOMEM` : échec d’allocation mémoire lors de la création de la catégorie  
- `ENOENT` : catégorie inexistante  
- `EEXIST` : catégorie déjà créée  
- `EUSERS` : nombre maximal d’utilisateurs (publishers ou subscribers) atteint  

---

## WRITE

### NOM
**ps_write** — publication d’un message

### DESCRIPTION

La fonction `write()` permet à un publisher d’écrire un message dans la catégorie.  
Le message précédent est écrasé et l’état de lecture des subscribers est réinitialisé.  
La copie des données est effectuée depuis l’espace utilisateur vers le noyau à l’aide de `copy_from_user()`.

De plus, si le premier publisher effectue un `write()`, l’état de la catégorie passe de `CAT_CONFIGURING` à `CAT_ACTIVE`.

### ERREURS

- `EBADF` : descripteur invalide ou non publisher  
- `EINVAL` : taille ou message invalide  
- `EFAULT` : erreur de copie mémoire  

---

### READ

#### NOM
**ps_read** — lecture d’un message

#### DESCRIPTION
La fonction `read()` permet à un subscriber de lire le dernier message publié. Chaque message ne peut être lu qu’une seule fois par subscriber. La copie vers l’espace utilisateur est réalisée via `copy_to_user()`.

#### ERREURS
- `EBADF` : descripteur invalide ou non subscriber
- `ENOMSG` : aucun message disponible
- `EAGAIN` : message déjà lu
- `EINVAL` : taille invalide
- `EFAULT` : erreur de copie mémoire

---

### CLOSE

#### NOM
**ps_close** — fermeture d’une connexion Pub/Sub

#### DESCRIPTION
La fonction `close()` supprime l’appelant de la liste des publishers ou subscribers de la catégorie. Le descripteur devient invalide après fermeture.

#### ERREURS
- `EBADF` : descripteur invalide

---

## 5. Conclusion

L’ensemble des exigences respecté dans la version 1 est respecté dans cette implémentation, avec l’ajout des nouvelles fonctionnalités introduites en version 2. La seule exception concerne l’exigence **V1-E6**, relative à la validation stricte de certaines combinaisons de flags lors de l’appel à `open()`. Cette exigence ne peut être totalement respectée en raison de la représentation binaire des flags définis dans `<fcntl.h>`, comme expliqué dans la section [OPEN](#open).