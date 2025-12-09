# Succube

Un pilote Publisher/Subscriber pour la communication asynchrone entre processus sur Linux.

## Getting started

Ce projet implémente un système de communication Publisher/Subscriber en trois versions progressives.


## Description

Succube implémente le modèle Publisher/Subscriber avec trois versions :

- **Version 1** : Bibliothèque C (mode sampling, 1 publisher / 4 subscribers)
- **Version 2** : Pilote noyau paramétrable (mode sampling)
- **Version 3** : Pilote noyau avec file FIFO (garantie de livraison)

## Usage

### API
```c
int open(char* p_categorie, int p_options, int p_mode);
int read(int p_fd, char* p_message, int p_size);
int write(int p_fd, char* p_message, int p_size);
int close(int p_fd);
int ioctl(int p_fd, int p_request, int p_options);  // V2/V3 uniquement
```

## Contributing

Projet académique - Contributions limitées aux membres de l'équipe.

### Structure
```
succube/
├── version-1/  # Bibliothèque
├── version-2/  # Pilote sampling
└── version-3/  # Pilote FIFO
```

## License

Projet académique - Université de Brest 2025

## Project status

En développement - Version 1 en cours
