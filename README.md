# ZINC Sandbox

![mainmenu](images/mainmenu.png)

## What is ZINC Sandbox?

ZINC Sandbox is an open source educational game that aids to teach
through interaction with a 16 bit ZINC CPU and 64 KB of RAM in  ZINC Assembly  language (ZASM), 
in a fashion of a line of connected levels, gradually increasing in challenge.

There is also the Sandbox Mode where the player is free to do whatever they please with the CPU

![emuhalted](images/editorN.png)

The game is written in C99 and uses SDL2 for rendering,  stylized as 80x30 16 color codepage 437 text mode.

![emuworking](images/editorR.png)

While the game is in pre-alpha, it is devoid of any level progression, so consider looking at the [ZINCBox Manual](ZINCBox_Manual.pdf) (Written by @BatteRaquette58) for a better experience

## Compiling

### Linux
Building begins from downloading the source code and cd-ing into it
Ensure you have installed git, sdl2 (or sdl2-compat), and any of the following C compilers: gcc, clang or cc (tcc if you specify bash build.sh -s)
after that, just execute the build.sh bash script

#### Arch Linux:
```
sudo pacman -S --needed git base-devel sdl2 gcc 
git clone https://github.com/Some-O-ne/ZINCSandbox
cd ZINCSandbox
bash build.sh
./build/zinc
```

#### Windows (Modern) (@BatteRaquette58  contribution)
Install Git Bash (for Windows)/msys (if you installed mingw using this). Execute `bash build.sh` with gcc/mingw installed (if bash complains about an unrecognized `\r`, remove all carriage return characters, or use the `dos2unix` utility).
#### Windows(XP)
pray

## Contributing
Thank you for your interest in contributing to ZINC! :D

Consider looking in [TODO.txt](TODO.txt) for info on what contributions are in highest need right now!

To contribute, fork the repository, commit your patches, then make a Pull Request from your fork to this repository