# Succube

Un pilote Publisher/Subscriber pour la communication asynchrone entre processus sur Linux.

## Getting started

Ce projet implémente un système de communication Publisher/Subscriber en trois versions progressives.

Already a pro? Just edit this README.md and make it your own. Want to make it easy? [Use the template at the bottom](#editing-this-readme)!

## Add your files

- [ ] [Create](https://docs.gitlab.com/ee/user/project/repository/web_editor.html#create-a-file) or [upload](https://docs.gitlab.com/ee/user/project/repository/web_editor.html#upload-a-file) files
- [ ] [Add files using the command line](https://docs.gitlab.com/topics/git/add_files/#add-files-to-a-git-repository) or push an existing Git repository with the following command:

```bash
cd existing_repo
git remote add origin https://gitlab-depinfo-2025.univ-brest.fr/e22408713/succube.git
git branch -M main
git push -uf origin main
```

## Integrate with your tools

- [ ] [Set up project integrations](https://gitlab-depinfo-2025.univ-brest.fr/e22408713/succube/-/settings/integrations)

## Collaborate with your team

- [ ] [Invite team members and collaborators](https://docs.gitlab.com/ee/user/project/members/)
- [ ] [Create a new merge request](https://docs.gitlab.com/ee/user/project/merge_requests/creating_merge_requests.html)
- [ ] [Automatically close issues from merge requests](https://docs.gitlab.com/ee/user/project/issues/managing_issues.html#closing-issues-automatically)
- [ ] [Enable merge request approvals](https://docs.gitlab.com/ee/user/project/merge_requests/approvals/)
- [ ] [Set auto-merge](https://docs.gitlab.com/user/project/merge_requests/auto_merge/)

## Test and Deploy

Use the built-in continuous integration in GitLab.

- [ ] [Get started with GitLab CI/CD](https://docs.gitlab.com/ee/ci/quick_start/)
- [ ] [Analyze your code for known vulnerabilities with Static Application Security Testing (SAST)](https://docs.gitlab.com/ee/user/application_security/sast/)
- [ ] [Deploy to Kubernetes, Amazon EC2, or Amazon ECS using Auto Deploy](https://docs.gitlab.com/ee/topics/autodevops/requirements.html)
- [ ] [Use pull-based deployments for improved Kubernetes management](https://docs.gitlab.com/ee/user/clusters/agent/)
- [ ] [Set up protected environments](https://docs.gitlab.com/ee/ci/environments/protected_environments.html)

***

## Description

Succube implémente le modèle Publisher/Subscriber avec trois versions :

- **Version 1** : Bibliothèque C (mode sampling, 1 publisher / 4 subscribers)
- **Version 2** : Pilote noyau paramétrable (mode sampling)
- **Version 3** : Pilote noyau avec file FIFO (garantie de livraison)

## Installation

### Prérequis
```bash
sudo apt-get install build-essential linux-headers-$(uname -r)
```

### Compilation
```bash
# Version 1
git checkout version-1
make && make test

# Versions 2 et 3
git checkout version-2  # ou version-3
make
sudo insmod succube.ko
```

## Usage

### API
```c
int open(char* p_categorie, int p_options, int p_mode);
int read(int p_fd, char* p_message, int p_size);
int write(int p_fd, char* p_message, int p_size);
int close(int p_fd);
int ioctl(int p_fd, int p_request, int p_options);  // V2/V3 uniquement
```

### Exemple Publisher
```c
int fd = open("/dev/succube0", O_CREAT | O_WRONLY, 0666);
char msg[] = "Hello!";
write(fd, msg, strlen(msg) + 1);
close(fd);
```

### Exemple Subscriber
```c
int fd = open("/dev/succube0", O_RDONLY, 0666);
char buffer[1024];
read(fd, buffer, sizeof(buffer));
printf("Reçu: %s\n", buffer);
close(fd);
```

## Support

- **Issues** : [GitLab Issues](https://gitlab-depinfo-2025.univ-brest.fr/e22408713/succube/-/issues)
- **Documentation** : Voir `specifications.pdf`

## Roadmap

- [ ] Version 1 : Bibliothèque mode sampling
- [ ] Version 2 : Pilote paramétrable  
- [ ] Version 3 : Mode FIFO

## Contributing

Projet académique - Contributions limitées aux membres de l'équipe.

### Structure
```
succube/
├── version-1/  # Bibliothèque
├── version-2/  # Pilote sampling
└── version-3/  # Pilote FIFO
```

## Authors and acknowledgment

**Auteur** : e22408713  
**Encadrement** : Département informatique, UBO

## License

Projet académique - Université de Brest 2025

## Project status

En développement - Version 1 en cours
