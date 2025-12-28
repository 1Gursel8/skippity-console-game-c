# Skippity Console Game in C

A dynamic, console-based implementation of the strategic board game **Skippity**, developed in C. This project features a colorful interface using ANSI escape codes, a custom file-based save system, and an AI opponent.

## 🚀 Features

* **Game Modes:**
    * 🧍‍♂️ **PvP:** Play against a friend on the same computer.
    * 🤖 **PvE (AI):** Challenge the computer (includes aggressive piece-capturing logic).
* **Dynamic Board:** Supports custom board sizes (from 6x6 to 20x20).
* **Save & Load System:** Save your game progress to a text file and resume later.
* **Undo/Redo:** Ability to take back moves or redo them.
* **Rich Interface:** Colorful board representation using ANSI codes.
* **Scoring System:** Tracks collected sets of 5 different colored pieces (Skippity rules).

## 🛠️ Installation & Usage

### 1. Clone the Repository
```bash
git clone https://github.com/1Gursel8/skippity-console-game-c.git
cd skippity-console-game-c
```

### 2. Compile
You can use `gcc` to compile the source code.
```bash
gcc src/main.c -o skippity
```

### 3. Run
* **Windows:**
    ```bash
    skippity.exe
    ```
* **Mac/Linux:**
    ```bash
    ./skippity
    ```

## 🎮 How to Play

1.  **Movement:** Players move by jumping over other pieces (checkers-style) to capture them.
2.  **Input:** The game asks for coordinates. First, select the piece you want to move, then select the destination.
    * *Example:* `3 4` (Select piece at Row 3, Col 4) -> `5 4` (Jump to Row 5, Col 4).
3.  **Goal:** Collect complete sets of 5 different colors (A, B, C, D, E). The player with the most complete sets wins.

## 📸 Screenshots

### 🖥️ Menus & Setup
The game features a comprehensive menu system and dynamic board initialization.

| Main Menu | Game Mode Selection | Board Setup |
| :---: | :---: | :---: |
| ![Main Menu](screenshots/menu1.png) | ![Mode Selection](screenshots/menu2.png) | ![Setup](screenshots/menu3.png) |

### ⚔️ Gameplay
Experience colorful gameplay with real-time board updates against a Player or AI.

| Initial Board | Mid-Game Action | End Game |
| :---: | :---: | :---: |
| ![Gameplay 1](screenshots/gaming1.png) | ![Gameplay 2](screenshots/gaming2.png) | ![Gameplay 3](screenshots/gaming3.png) |

## 👤 Author

**Gürsel Uyanık**
* Computer Engineering Student
* GitHub: [1Gursel8](https://github.com/1Gursel8)

---
*This project was developed for educational purposes.*