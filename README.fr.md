# SoundBoardTTY 🎵

[![Langage : C](https://img.shields.io/badge/language-C-00599C?logo=c)](src/)
[![Plateforme : Linux](https://img.shields.io/badge/platform-Linux-FCC624?logo=linux&logoColor=black)](#-prérequis)
[![Licence](https://img.shields.io/badge/license-free%20with%20attribution-blue)](LICENSE.md)

Une soundboard simple pour le terminal (**TTY**) : joue tes sons depuis une interface **ncurses** ou directement en ligne de commande. Supporte le **MP3**, le **WAV** et tous les formats que **mpv** sait lire.

> 🇬🇧 English version: [README.md](README.md)

![Menu principal](assets/menu.png)
![Liste des sons](assets/sound-list.png)

## 🚀 Fonctionnalités

- Interface **ncurses** au clavier : jouer, ajouter, modifier et supprimer des sons.
- Recherche d'un son par son nom (`s` dans une liste de sons).
- Classement des sons par **catégorie**.
- Réglage du volume du système depuis l'application (ALSA).
- Toutes les actions sont aussi disponibles en **ligne de commande**.

## 📋 Prérequis

> [!WARNING]
> SoundBoardTTY fonctionne **uniquement sous Linux** (pour l'instant).

| Distribution    | Paquets                                                 |
| --------------- | ------------------------------------------------------- |
| Debian / Ubuntu | `build-essential libmpv-dev libncurses-dev alsa-utils`  |
| Arch Linux      | `base-devel mpv ncurses alsa-utils`                     |
| Fedora          | `gcc make mpv-libs-devel ncurses-devel alsa-utils`      |

`./dependencies.sh` les installe pour toi (il demande avant d'installer quoi que ce soit). `alsa-utils` ne sert qu'au menu du volume.

## 🛠 Installation

### Installation rapide

```bash
curl -fsSL https://raw.githubusercontent.com/VivicatcHub/SoundBoardTTY/main/install.sh | bash
```

Le script télécharge les dernières sources, installe les dépendances, compile `sbtty` et l'installe dans `/usr/local/bin`.

### Depuis les sources

```bash
git clone https://github.com/VivicatcHub/SoundBoardTTY.git
cd SoundBoardTTY
./dependencies.sh      # optionnel
make
sudo make install      # ou : make install PREFIX=~/.local
```

Désinstallation : `sudo make uninstall`.

## 🎮 Utilisation

Ouvrir l'interface (en anglais) :

```bash
sbtty
```

| Touche         | Action                                  |
| -------------- | --------------------------------------- |
| `↑` / `↓`      | Se déplacer dans les menus              |
| `Entrée`       | Valider                                 |
| `s`            | Rechercher un son par son nom           |
| `q`            | Revenir en arrière / quitter            |
| `←` / `→`      | Changer le volume (menu du volume)      |

![Rechercher un son](assets/search.png)
![Modifier un son](assets/update.png)

### Ligne de commande

| Option                                         | Description                      |
| ---------------------------------------------- | -------------------------------- |
| `-h`, `--help`                                 | Affiche l'aide                   |
| `-a`, `--add <name> <path> [type]`             | Ajoute un son                    |
| `-u`, `--update <old_name> <name> <path> <type>` | Modifie un son (`""` garde la valeur actuelle) |
| `-d`, `--delete <name>`                        | Supprime un son                  |
| `-p`, `--play <name>`                          | Joue un son                      |

![Ligne de commande](assets/cli.png)

> [!NOTE]
> La liste de tes sons est enregistrée dans `~/SoundBoardTTY_sounds.txt`. Les fichiers audio restent là où ils sont : aucun son n'est fourni avec l'application.

## 📌 Objectifs futurs

- Rendre le moteur audio modulable (SDL2_mixer, SoX, ffmpeg…).
- Supporter d'autres plateformes que Linux.

## 👥 Contributeurs

- **Vivicaty** — [@VivicatcHub](https://github.com/VivicatcHub)
- **Léonard Leroy** — [@LeonardLeroy](https://github.com/LeonardLeroy)

Envie d'aider ? Lis [CONTRIBUTING.md](CONTRIBUTING.md).

## 📄 Licence

Libre d'utilisation, de modification et de vente, à condition de créditer **Vivicaty** et **LeonardLeroy**. Voir [LICENSE.md](LICENSE.md).
