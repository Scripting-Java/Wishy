# Wishy
Wishy is my first C++ project and I made it to start learning C++
It's a terminal based wishlist manager.
You can save your wishlists for later and then load them.
It works like a scratchpad that saves to a .txt file.

## Features
- Create Multiple Wishlists(Constrained by system storage though)
- Add & Edit Wishlist items 
- Delete wishlists or wishlist items
- Get randomized gift recs w/ age, pricepoint, and a small reason.
Take these with a grain of salt, individual people will vary on what they want and stuff.
- One note. Saving must be to wishlists.txt, and there already must be a wishlists.txt to load a wishlist because there's some special formatting in my code. If you would like to use your own formatting, simply change the line like "-----" in save and load functions.

## Built W/
Built w/ c++ and clang++
I used these libraries:
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <fstream>

## Run instructions
- Prereq. You need a c++ compiler that can compile c++ 17

## Only tested macOS so these are internet generic instructions

## macOS / Linux 

Clone the repository:

git clone https://github.com/Scripting-Java/Wishy.git
cd Wishy

Compile:
clang++ -std=c++17 -Wall -Wextra main.cpp -o Wishy

Run:
./Wishy

## Windows

Run: 
g++ -std=c++17 -Wall -Wextra main.cpp -o Wishy.exe

Run:
Wishy.exe