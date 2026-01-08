#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>
using namespace std;
enum Difficulty { EASY = 1, MEDIUM = 2, HARD = 3 , MIX = 4 };
enum Operation { ADDITION = 1, SUBTRACTION = 2, MULTIPLICATION = 3, DIVISION = 4, RANDOM = 5 };
struct Colors {
	const string RESET = "\033[0m";
	const string RED = "\033[31m";
	const string GREEN = "\033[32m";
	const string YELLOW = "\033[33m";
};
struct GameOptions {
	Difficulty difficulty;
	Operation operation;
	short numberOfQuestions;
	short RightAnswers;
	short WrongAnswers;
};
struct EveryQuestion {
	short firstNumber;
	short secondNumber;
	Operation operation;
	int userAnswer;
	short correctAnswer;
};
void ClearScreen() {
	cout << "\033[2J\033[H";
}
short ReadNumber(const string& message,short min, short max) {
	short number;
	do {
		cout << message;
		if (!(cin >> number)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			number = 0;
			cout << "Invalid input. Please enter a number." << endl;
		}
	} while (number < min || number > max);
	return number;
}
short GetRandomNumber(short min,short max) {
	return rand() % (max - min + 1) + min;
}
void PrepareTheNumbers(const GameOptions& option, EveryQuestion &question) {
	switch (option.difficulty) {
		case EASY:
			question.firstNumber = GetRandomNumber(1,10);
			question.secondNumber = GetRandomNumber(1,10);
			break;
		case MEDIUM:
			question.firstNumber = GetRandomNumber(10,50);
			question.secondNumber = GetRandomNumber(10,50);
			break;
		case HARD:
			question.firstNumber = GetRandomNumber(50,100);
			question.secondNumber = GetRandomNumber(50,100);
			break;
		case MIX:
			question.firstNumber = GetRandomNumber(1,100);
			question.secondNumber = GetRandomNumber(1,100);
			break;
	}
} 
void PrepareTheOperation(const GameOptions& option, EveryQuestion &question) {
	if (option.operation == RANDOM) {
		question.operation = Operation(GetRandomNumber(1,4));
	} else {
		question.operation = option.operation;
	}
}
void GettingTheAnswer(EveryQuestion& question) {
	switch (question.operation) {
		case ADDITION:
			question.correctAnswer = question.firstNumber + question.secondNumber;
			break;
		case SUBTRACTION:
			question.correctAnswer = question.firstNumber - question.secondNumber;
			break;
		case MULTIPLICATION:
			question.correctAnswer = question.firstNumber * question.secondNumber;
			break;
		case DIVISION:
			if (question.secondNumber == 0)
				question.secondNumber = 1;
			question.correctAnswer = question.firstNumber / question.secondNumber;
			break;
	}
}
void DisplayQuestion(const EveryQuestion& question) {
	switch (question.operation) {
		case ADDITION:
			cout << question.firstNumber << " + " << question.secondNumber << endl;
			cout << "-------------------------" << endl;
			break;
		case SUBTRACTION:
			cout << question.firstNumber << " - " << question.secondNumber << endl;
			cout << "-------------------------" << endl;
			break;
		case MULTIPLICATION:
			cout << question.firstNumber << " * " << question.secondNumber << endl;
			cout << "-------------------------" << endl;
			break;
		case DIVISION:
			cout << question.firstNumber << " / " << question.secondNumber << endl;
			cout << "-------------------------" << endl;
			break;
	}
}
void CheckingTheAnswer(GameOptions &options,const Colors& color, EveryQuestion& question) {
	if (question.userAnswer == question.correctAnswer) {
		cout << color.GREEN << "Correct!" << color.RESET << endl;
		options.RightAnswers++;

	} else {
		cout << color.RED << "Wrong! The correct answer is: " << question.correctAnswer << color.RESET << endl;
		options.WrongAnswers++;
	}
}
void DisplayFinalResults(const Colors& color, const GameOptions& options) {
	if (options.RightAnswers > options.WrongAnswers) {
		cout << color.GREEN << "Congratulations! You won the game!" << color.RESET << endl;
	}
	else {
		cout << color.RED << "Better luck next time!" << color.RESET << endl;
	}
	cout << "Right Answers: " << options.RightAnswers << endl;
	cout << "Wrong Answers: " << options.WrongAnswers << endl;
}
void AskingForDisplayFinalResults(const Colors& color, const GameOptions& options) {
	char choice;
	do {
		cout << color.YELLOW <<"Do you want to see your final results? (Y/N): " << color.RESET;
		cin >> choice;
		choice = toupper(choice);
		if (choice == 'Y') {
			DisplayFinalResults(color, options);
		}
		else if (choice != 'N') {
			cout << color.RED << "Invalid choice. Please enter Y or N." << color.RESET << endl;
		}
	} while (choice != 'Y' && choice != 'N');
}
void PlayGame(GameOptions &options, const Colors& color, EveryQuestion &question) {
	for (int i = 1; i <= options.numberOfQuestions; i++) {
		cout << "Question [" << to_string(i) << "/" << to_string(options.numberOfQuestions) << "]" << endl;
		PrepareTheNumbers(options, question);
		PrepareTheOperation(options,question);
		DisplayQuestion( question);
		GettingTheAnswer(question);
		question.userAnswer = ReadNumber("Your Answer: ", -10000,10000);
		CheckingTheAnswer(options,color, question);
	}
	AskingForDisplayFinalResults(color, options);
}
void startGame(GameOptions &options,const Colors& color, EveryQuestion &question) {
	char playAgain;
	do {
		ClearScreen();
		cout << color.YELLOW << "Welcome to the Math Game!" << color.RESET << endl;
		options.RightAnswers = 0;
		options.WrongAnswers = 0;
		options.numberOfQuestions = ReadNumber("Enter number of questions (1-20): ", 1, 20);
		options.difficulty = Difficulty(ReadNumber("Select Difficulty Level:\n1. Easy\n2. Medium\n3. Hard\n4. Mix\n", 1, 4));
		options.operation = Operation(ReadNumber("Select Operation:\n1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n5. Random\n", 1, 5));
		PlayGame(options, color, question);
		cout << "Do you want to play again? (Y/N): ";
		cin >> playAgain;
		playAgain = toupper(playAgain);
		do {
			if (playAgain != 'Y' && playAgain != 'N') {
				cout << "Invalid choice. Please enter Y or N: ";
				cin >> playAgain;
				playAgain = toupper(playAgain);
			}
		} while (playAgain != 'Y' && playAgain != 'N');
	} while (playAgain == 'Y');
	ClearScreen();
	cout << "Thank you for playing the Math Game! Goodbye!" << endl;
}
int main() {
	srand(static_cast<unsigned int>(time(0)));
	Colors color;
	GameOptions options;
	EveryQuestion question;
	startGame(options,color,question);
	return 0;
}