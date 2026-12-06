#include <cctype>
#include <iostream>
#include <random>
#include <sstream>
#include <string>

// Constants for the guessing range
const int MIN_NUMBER = 1;
const int MAX_NUMBER = 100;

// Function prototypes
int generateRandomNumber(std::mt19937& generator, int minVal, int maxVal);
int getValidGuess(int minVal, int maxVal);
bool askPlayAgain();
bool playGame(std::mt19937& generator);

int main() {
    // Seed the Mersenne Twister (mt19937) random number generator
    std::random_device rd;
    std::mt19937 generator(rd());

    std::cout << "==========================================\n";
    std::cout << "      Welcome to Number Guessing Game     \n";
    std::cout << "==========================================\n";

    bool keepPlaying = true;
    while (keepPlaying) {
        // Run one round; returns false if the input stream ends unexpectedly (EOF)
        if (!playGame(generator)) {
            std::cout << "\nInput stream closed. Exiting game.\n";
            break;
        }
        keepPlaying = askPlayAgain();
    }

    std::cout << "\nThanks for playing! Goodbye!\n";
    return 0;
}

// Generates a random integer between minVal and maxVal (inclusive)
int generateRandomNumber(std::mt19937& generator, int minVal, int maxVal) {
    std::uniform_int_distribution<int> distribution(minVal, maxVal);
    return distribution(generator);
}

// Reads and validates a guess within [minVal, maxVal]; returns -1 on EOF
int getValidGuess(int minVal, int maxVal) {
    std::string line;

    while (true) {
        std::cout << "Enter your guess (" << minVal << "-" << maxVal << "): ";
        if (!std::getline(std::cin, line)) {
            return -1;
        }

        std::istringstream iss(line);
        int guess = 0;
        char extra = '\0';

        // Reject empty input, non-numeric text, or trailing invalid characters (e.g. "12abc")
        if (!(iss >> guess) || (iss >> extra)) {
            std::cout << "Invalid input! Please enter a whole number between "
                      << minVal << " and " << maxVal << ".\n";
            continue;
        }

        // Reject numbers outside the allowed 1-100 range
        if (guess < minVal || guess > maxVal) {
            std::cout << "Out of range! Please enter a number between "
                      << minVal << " and " << maxVal << ".\n";
            continue;
        }

        return guess;
    }
}

// Plays one complete round of the Number Guessing Game; returns false on EOF
bool playGame(std::mt19937& generator) {
    int secretNumber = generateRandomNumber(generator, MIN_NUMBER, MAX_NUMBER);
    int attempts = 0;

    std::cout << "\nI have picked a secret number between "
              << MIN_NUMBER << " and " << MAX_NUMBER << ".\n";
    std::cout << "Try to guess it!\n\n";

    while (true) {
        int guess = getValidGuess(MIN_NUMBER, MAX_NUMBER);
        if (guess == -1) {
            return false;
        }

        attempts++;

        if (guess > secretNumber) {
            std::cout << "Too High! Try a smaller number.\n";
        } else if (guess < secretNumber) {
            std::cout << "Too Low! Try a larger number.\n";
        } else {
            std::cout << "\nCongratulations! You guessed the number "
                      << secretNumber << " correctly!\n";
            std::cout << "Total attempts: " << attempts << "\n";
            return true;
        }
    }
}

// Prompts the user to play again; validates y/n input and returns false on EOF
bool askPlayAgain() {
    std::string line;

    while (true) {
        std::cout << "\nWould you like to play again? (y/n): ";
        if (!std::getline(std::cin, line)) {
            return false;
        }

        std::istringstream iss(line);
        std::string response;
        char extra = '\0';

        if (!(iss >> response) || (iss >> extra)) {
            std::cout << "Invalid choice! Please enter 'y' for yes or 'n' for no.\n";
            continue;
        }

        // Convert response to lowercase for case-insensitive comparison
        for (char& ch : response) {
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        }

        if (response == "y" || response == "yes") {
            return true;
        }
        if (response == "n" || response == "no") {
            return false;
        }

        std::cout << "Invalid choice! Please enter 'y' for yes or 'n' for no.\n";
    }
}
