# Number Guessing Game (C++)

A simple interactive Number Guessing Game developed using C++ where users guess a randomly generated number between 1 and 100.

## Features

- **Random Number Generation**: Uses modern C++ `<random>` with `std::mt19937` and `std::uniform_int_distribution` to pick a number from `1` to `100`
- **Helpful Hints**: Displays **Too High** or **Too Low** feedback after each guess
- **Attempt Counter**: Tracks and displays how many valid guesses it took to win
- **Input Validation**: Safely rejects non-numeric characters, trailing garbage (like `12abc`), empty lines, and out-of-range numbers (`< 1` or `> 100`)
- **Replay Support**: Allows playing multiple rounds until the user chooses to quit
- **Beginner-Friendly Design**: Organized into clean, modular functions with clear comments

## Project Structure

```text
number-guessing-game-cpp/
├── main.cpp       # Main C++ source code
├── README.md      # Project documentation
├── .gitignore     # Ignores compiled executables and IDE/OS artifacts
└── LICENSE        # MIT License
```

## Prerequisites

- A C++ compiler such as `g++` (GCC / MinGW-w64) supporting C++17 or newer

## Build & Run

Compile the program with `g++`:

```bash
g++ -Wall -Wextra -std=c++17 main.cpp -o number_guessing_game
```

Run the executable:

- **Windows (PowerShell / CMD)**:
  ```powershell
  .\number_guessing_game.exe
  ```
- **Linux / macOS**:
  ```bash
  ./number_guessing_game
  ```

## Example Gameplay

```text
==========================================
      Welcome to Number Guessing Game     
==========================================

I have picked a secret number between 1 and 100.
Try to guess it!

Enter your guess (1-100): 50
Too Low! Try a larger number.
Enter your guess (1-100): 75
Too High! Try a smaller number.
Enter your guess (1-100): 63

Congratulations! You guessed the number 63 correctly!
Total attempts: 3

Would you like to play again? (y/n): n

Thanks for playing! Goodbye!
```

## License

This project is licensed under the [MIT License](LICENSE).
