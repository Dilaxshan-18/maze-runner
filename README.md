# Maze Runner – Multi-Floor Capture-the-Flag Game

This project is an academic implementation of a multi-floor maze runner game developed using the C programming language.

The system simulates multiple players moving inside a structured 3-floor maze using dice-based movement and direction rules.
Players navigate through walls, stairs and poles in order to reach and capture a hidden flag.

The game demonstrates structured programming, file handling and modular design using header and source files.

Objectives
Implement a turn-based maze game using C.
Simulate player movement using random dice.
Support multiple players in the same maze.
Implement walls that block movement.
Implement stairs and poles to move between floors.
Load maze configuration from external text files.
Detect the winning condition when a player captures the flag.

maze-runner/
│
├── game/
│   ├── main.c
│   ├── game.c
│   └── game.h
│
├── Txt/
│   ├── seed.txt
│   ├── flag.txt
│   ├── walls.txt
│   ├── stairs.txt
│   └── poles.txt
│
└── README.md

Technologies Used:
  C Programming Language
  Standard C Library
  File handling
  Random number generation
  Modular programming with header files

Game Description

 The game contains:
   3 floors
   A fixed-size maze per floor
   Three players: A, B and C
  One hidden flag
Static maze objects:
  Walls
  Stairs
  Poles
Players take turns rolling dice and moving inside the maze until one player captures the flag.

How to Compile and Run

From the project root directory:

gcc src/main.c src/game.c -o maze_runner


Run the program:

./maze_runner
