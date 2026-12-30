# chess_c

A chess engine and game written in C from scratch.

<p align="center">
  <img width="48%" alt="menu" src="https://github.com/user-attachments/assets/e6e7f5d9-04b8-496d-97f9-f1c19165dcb9" />
  <img width="48%" alt="settings" src="https://github.com/user-attachments/assets/705ccdf3-7c46-4d3b-a43c-03dd8b863fae" />
  <img width="48%" alt="board-white" src="https://github.com/user-attachments/assets/7bd7b1a4-802b-4198-8cc5-7501afdd15c6" />
  <img width="48%" alt="board-black" src="https://github.com/user-attachments/assets/cfb372fc-e18d-428a-bb09-34ded579ffa5" />
</p>

To run the project please clone it

## Getting Started

Clone the repository:

```sh
gh repo clone theokooznetsoff/chess_c
cd chess_c
```
Build it from the base directory

```sh
make chess
```

To run it:

```sh
./build/chess
```

The executable will be in the `build` folder

## Known limitations:

Draw by insufficient material is not implemented yet. All other rules are.


### Acknowledgments

Piece values and piece square tables are from Tomasz Michniewski's Simplified Evaluation Function

https://chessprogramming.org/Simplified_Evaluation_Function

The menu started from the examples from NCURSES Programming HOWTO by Pradeep Padala.

https://tldp.org/HOWTO/NCURSES-Programming-HOWTO/menus.html

The pseudorandom number generator is based on the SplitMix64 algorithm by Sebastiano Vigna.

https://prng.di.unimi.it/splitmix.c
