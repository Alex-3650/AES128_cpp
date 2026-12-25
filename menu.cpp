

#include <iostream>
#include "menu.h"
#include "constants.h"
#include "text_cipher.h"
#include "file_io.h"

const char MENU_ENCRYPT_CONSOLE = '1';
const char MENU_DECRYPT_CONSOLE = '2';
const char MENU_ENCRYPT_FILE = '3';
const char MENU_DECRYPT_FILE = '4';
const char MENU_RUN_TESTS = '5';
const char MENU_EXIT = '0';
const char UNKNOWN_OPTION_MESSAGE[] = "Unknown option, try again.";

static void discardRestOfLine() {
	char symbol = '\0';
	while (std::cin.get(symbol) && symbol != '\n') {
	}
}

// Reads one line. Returns false when the input has ended.
static bool readLine(char* buffer) {
	std::cin.getline(buffer, LINE_BUFFER_SIZE);
	if (std::cin.fail() && !std::cin.eof()) {
		std::cin.clear();
		discardRestOfLine();
	}
	return !std::cin.fail();
}

static bool processText(bool encrypt, const char* input, const char* key, char* result, const char*& errorMessage) {
	if (encrypt) {
		return encryptText(input, key, result, errorMessage);
	}
	return decryptText(input, key, result, errorMessage);
}

static void handleConsole(bool encrypt) {
	char input[LINE_BUFFER_SIZE];
	char key[LINE_BUFFER_SIZE];
	char result[LINE_BUFFER_SIZE];
	const char* errorMessage = nullptr;
	std::cout << (encrypt ? "Message: " : "Ciphertext (hex): ");
	readLine(input);
	std::cout << "Key (16 characters): ";
	readLine(key);
	if (processText(encrypt, input, key, result, errorMessage)) {
		std::cout << "Result: " << result << '\n';
	}
	else {
		std::cout << "Error: " << errorMessage << '\n';
	}
}

static void handleFile(bool encrypt) {
	char path[LINE_BUFFER_SIZE];
	char firstLine[LINE_BUFFER_SIZE];
	char secondLine[LINE_BUFFER_SIZE];
	char result[LINE_BUFFER_SIZE];
	const char* errorMessage = nullptr;
	std::cout << "Input file path: ";
	readLine(path);
	if (!readTwoLines(path, firstLine, secondLine)) {
		std::cout << "Error: cannot read two lines (message and key) from the file.\n";
		return;
	}
	if (!processText(encrypt, firstLine, secondLine, result, errorMessage)) {
		std::cout << "Error: " << errorMessage << '\n';
		return;
	}
	if (writeResult(RESULT_FILE_NAME, result)) {
		std::cout << "Done. The result was written to " << RESULT_FILE_NAME << '\n';
	}
	else {
		std::cout << "Error: cannot write the result file.\n";
	}
}

static void printMenu() {
	std::cout << "\n=== AES-128 ===\n";
	std::cout << MENU_ENCRYPT_CONSOLE << ") Encrypt (console)\n";
	std::cout << MENU_DECRYPT_CONSOLE << ") Decrypt (console)\n";
	std::cout << MENU_ENCRYPT_FILE << ") Encrypt (from file)\n";
	std::cout << MENU_DECRYPT_FILE << ") Decrypt (from file)\n";
	std::cout << MENU_RUN_TESTS << ") Run self-tests\n";
	std::cout << MENU_EXIT << ") Exit\n";
	std::cout << "Choice: ";
}

// Returns false when the user chose to exit.
static bool executeChoice(const char* choice) {
	if (textLength(choice) != 1) {
		std::cout << UNKNOWN_OPTION_MESSAGE << '\n';
		return true;
	}
	switch (choice[0]) {
		case MENU_ENCRYPT_CONSOLE:
			handleConsole(true);
			break;
		case MENU_DECRYPT_CONSOLE:
			handleConsole(false);
			break;
		case MENU_ENCRYPT_FILE:
			handleFile(true);
			break;
		case MENU_DECRYPT_FILE:
			handleFile(false);
			break;
		case MENU_EXIT:
			return false;
		default:
			std::cout << UNKNOWN_OPTION_MESSAGE << '\n';
	}
	return true;
}

void runMenu() {
	char choice[LINE_BUFFER_SIZE];
	bool running = true;
	while (running) {
		printMenu();
		running = readLine(choice) && executeChoice(choice);
	}
}
