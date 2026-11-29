# Number Quest

A console-based number-guessing game written in C for the FOCP-I mini project.

## Team: lolstars

## Team: lolstars

| Name | Roll No. | GitHub Profile |
|------|----------|----------------|
| Tushar Aneja | 26CSU203 | https://github.com/TusharAneja2008 |
| Yash Nandal | 26CSU222 | https://github.com/<yash-username> |
| Dhairya Tuteja | 26CSU208 | https://github.com/<dhairya-username> |
| Pushkar Thakur | 26CSU190 | https://github.com/<pushkar-username> |
| Vineet | 26CSU312 | https://github.com/<vineet-username> |

## Description
The computer picks a secret number and the player tries to guess it within a
limited number of attempts. After every guess the game says whether the guess
was too high or too low. A better score is awarded for finding the number in
fewer attempts.

## Features
- Menu-driven interface (Play, Instructions, Best Scores, Exit)
- Three difficulty levels (Easy 1-50, Medium 1-100, Hard 1-200)
- Random secret number for every round
- Higher / lower hints after each guess
- Attempt counter and score calculation
- Best score tracked per level for the session
- Input validation (letters, empty input and out-of-range numbers are rejected)
- Play-again option

## How to compile and run
```
gcc -Wall main.c -o number_quest
./number_quest          # on Windows: number_quest.exe
```

## Project structure
```
Project_Number_Quest/
├── main.c
├── README.md
├── screenshots/   (menu, gameplay, result)
└── docs/          (completed documentation template)
```
