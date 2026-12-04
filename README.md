# SoundBoardTTY 🎵

[![Language: C](https://img.shields.io/badge/language-C-00599C?logo=c)](src/)
[![Platform: Linux](https://img.shields.io/badge/platform-Linux-FCC624?logo=linux&logoColor=black)](#-prerequisites)
[![License](https://img.shields.io/badge/license-free%20with%20attribution-blue)](LICENSE.md)

A simple soundboard for the terminal (**TTY**): play your sounds from an **ncurses** interface or straight from the command line. Supports **MP3**, **WAV** and every format **mpv** can read.

> 🇫🇷 Version française : [README.fr.md](README.fr.md)

![Main menu](assets/menu.png)
![Sound list](assets/sound-list.png)

## 🚀 Features

- Keyboard-driven **ncurses** interface: play, add, update and delete sounds.
- Search a sound by name (`s` in any sound list).
- Sort your sounds by **category**.
- Change the system volume from the app (ALSA).
- Every action is also available from the **command line**.

## 📋 Prerequisites

> [!WARNING]
> SoundBoardTTY works on **Linux only** (for now).

| Distribution    | Packages                                                |
| --------------- | ------------------------------------------------------- |
| Debian / Ubuntu | `build-essential libmpv-dev libncurses-dev alsa-utils`  |
| Arch Linux      | `base-devel mpv ncurses alsa-utils`                     |
| Fedora          | `gcc make mpv-libs-devel ncurses-devel alsa-utils`      |

`./dependencies.sh` installs them for you (it asks before installing anything). `alsa-utils` is only needed for the volume menu.

## 🛠 Installation

### Quick install

```bash
curl -fsSL https://raw.githubusercontent.com/VivicatcHub/SoundBoardTTY/main/install.sh | bash
```

It downloads the latest sources, installs the dependencies, builds `sbtty` and installs it in `/usr/local/bin`.

### From source

```bash
git clone https://github.com/VivicatcHub/SoundBoardTTY.git
cd SoundBoardTTY
./dependencies.sh      # optional
make
sudo make install      # or: make install PREFIX=~/.local
```

Uninstall with `sudo make uninstall`.

## 🎮 Usage

Open the interface:

```bash
sbtty
```

| Key            | Action                              |
| -------------- | ----------------------------------- |
| `↑` / `↓`      | Move in the menus                   |
| `Enter`        | Select                              |
| `s`            | Search a sound by name              |
| `q`            | Go back / quit                      |
| `←` / `→`      | Change the volume (volume menu)     |

![Search a sound](assets/search.png)
![Update a sound](assets/update.png)

### Command line

| Option                                         | Description                    |
| ---------------------------------------------- | ------------------------------ |
| `-h`, `--help`                                 | Show the help                  |
| `-a`, `--add <name> <path> [type]`             | Add a sound                    |
| `-u`, `--update <old_name> <name> <path> <type>` | Update a sound (`""` keeps the current value) |
| `-d`, `--delete <name>`                        | Delete a sound                 |
| `-p`, `--play <name>`                          | Play a sound                   |

![Command line](assets/cli.png)

> [!NOTE]
> Your sounds are listed in `~/SoundBoardTTY_sounds.txt`. The audio files themselves stay where they are: no sound is bundled with the app.

## 📌 Future goals

- Make the audio backend modular (SDL2_mixer, SoX, ffmpeg…).
- Support other platforms than Linux.

## 👥 Contributors

- **Vivicaty** — [@VivicatcHub](https://github.com/VivicatcHub)
- **Léonard Leroy** — [@LeonardLeroy](https://github.com/LeonardLeroy)

Want to help? Read [CONTRIBUTING.md](CONTRIBUTING.md).

## 📄 License

Free to use, modify and sell, as long as **Vivicaty** and **LeonardLeroy** are credited. See [LICENSE.md](LICENSE.md).
