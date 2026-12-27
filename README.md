# A gaming interface developed using C++ 
based on [sfml-snake] 
by Sidhin S Thomas (c) 2016, licensed under GPL v3.

Dependencies Required:
+ g++ compiler
+ sfml v3.0 (minimum) 

1. Install sfml libraries on Linux (Debian):
```
sudo apt-get install libsfml-dev 
```
2. Download the repository
3. Run locally: 
```
g++ -std=c++20 -I. main.cpp core/*.cpp ui/*.cpp -lsfml-graphics -lsfml-window -lsfml-system -o snake && ./snake

```



