# Quiz Competition Game

A menu-driven, turn-based college quiz application written in **C (C99)**. It supports 2–4 players, five question categories, automatic scoring, streak bonuses, a live scoreboard, winner announcements, and persistent results.

## Features

- Register **2 to 4 players** with unique names.
- Choose one of five categories:
  - General Knowledge
  - Science
  - Technology
  - Sports
  - C Programming
- Play 3 rounds; each player answers one question per round.
- Each question has four multiple-choice options (A–D).
- Questions are shuffled using the Fisher–Yates algorithm, so a question is not repeated within a game.
- Earn 10 points for a correct answer.
- Earn an additional 5-point streak bonus for each consecutive correct answer after the first.
- View the live scoreboard after every round.
- Announce a winner or joint winners.
- Save results to `quiz_results.txt`, view the top-10 leaderboard, and view the five most recent games.
- Validate player names, menu choices, categories, and answers.

## Requirements

- Windows, Linux, or macOS
- GCC / MinGW GCC (Clang is also supported)
- A terminal or C IDE such as VS Code or Code::Blocks

## Compile

Open a terminal in the project folder and run:

```bash
gcc -std=c99 -Wall -Wextra -pedantic quiz_game.c -o quiz_game
```

## Run

**Linux / macOS**

```bash
./quiz_game
```

**Windows PowerShell**

```powershell
.\quiz_game.exe
```

## Main Menu

1. Start New Quiz
2. View Instructions
3. View Leaderboard
4. View Previous Results
5. Exit Game

## Scoring

| Event | Points | Streak |
|---|---:|---|
| First correct answer in a row | 10 | Becomes 1 |
| Second or later consecutive correct answer | 15 | Increases by 1 |
| Wrong answer | 0 | Resets to 0 |

The streak is tracked separately for each player and continues across the three rounds.

## Project Structure

```text
quiz-competition-game/
├── quiz_game.c       # Complete C99 application
├── README.md         # Project overview and instructions
└── .gitignore        # Excludes executable and generated result file
```

## Data Storage

The program automatically creates `quiz_results.txt` in the folder from which it is run. It appends one record per player in this format:

```text
game|date|category|name|score
```

The result file is generated at runtime and is intentionally excluded from Git by `.gitignore`.

## C Concepts Demonstrated

- Data types, operators, and conditional statements
- `switch-case`, `for`, `while`, and `do-while`
- Arrays and strings
- Structures and enumerations
- Pointers
- Functions and modular program design
- Random number generation
- File handling (`fopen`, `fprintf`, `fscanf`, `fclose`)
- Input validation and string handling

## Limitations

- Questions are built into the source code; changing the question bank requires recompilation.
- Players share one computer and keyboard.
- There is no time limit for answering.
- Player names accept English letters and spaces only.
- Results are stored in a plain-text file.

## Future Enhancements

- Load questions from an external text file.
- Add a timer for each question.
- Introduce difficulty levels and different point values.
- Add a sudden-death round for ties.
- Add an administrator menu to manage questions.
- Develop a graphical or networked version with separate buzzers.

## Team

- HARI S
- BHUVAN S
- HARISH NJ
- SANJAY S

**Institution:** KPR Institute of Engineering and Technology  
**Department:** Electronics and Communication Engineering  
**Course:** C Programming  
**Academic Year:** 2026–2027

## Reference

Prepared from the team's *Quiz Competition Game – C Programming Team Mini Project, Assignment No. 2* report.
