# Snake game
A snake game developing using C++ and its libraries (SFML) based on [sfml-snake] 
by Sidhin S Thomas (c) 2016, licensed under GPL v3.

## Modifications
+ Upgraded the code to be compatible with the latest SFML version (3.0.2).
+ Removed the non - essential files to reduce complexity.
  
## Get Started
Getting started is fairly simple with minimal possible steps.

### Dependencies Required:
Since, CMakeLists.txt is purged, the project only runs on Linux.

+ g++ compiler
+ SFML v3.0 (minimum)
  
### Steps:
1. Install sfml libraries on Linux (Debian):
```
sudo apt-get install libsfml-dev 
```
For your Operating System, refer the documentation:
<https://www.sfml-dev.org/tutorials/3.1/#getting-started>

2. Clone the repository. 
3. Run locally: 
```
g++ -std=c++20 -I. main.cpp core/*.cpp ui/*.cpp -lsfml-graphics -lsfml-window -lsfml-system -o snake && ./snake

```
## Tech Stack:

+ g++ compiler
+ Linux (Ubuntu 26.04.2 LTS) CLI
+ Vim as text editor
+ C++

## Images: 

(https://github.com/voidox29/game/blob/main/images/Screenshot%20From%202026-12-29%2021-28-50.png)

(https://github.com/voidox29/game/blob/main/images/Screenshot%20From%202026-12-29%2021-29-04.png)
  
## Upcoming updates: 
These are some features I wish to include. 

+ Sound
+ Multiple fonts

Help and/or constructive critiques are welcomed. 

