#include <vector>
#include <string>
#include <iostream>
#include <sstream>

class Solution {
public:
    std::vector<std::string> fullJustify(std::vector<std::string>& words, int maxWidth) {
        std::vector<std::string> result;
        std::vector<std::string> currentLine;
        int currentLength = 0;
        
        for (const std::string& word : words) {
            if (currentLength + word.length() + currentLine.size() <= maxWidth) {
                currentLine.push_back(word);
                currentLength += word.length();
            } else {
                result.push_back(justifyLine(currentLine, currentLength, maxWidth, false));
                currentLine = {word};
                currentLength = word.length();
            }
        }
        
        result.push_back(justifyLine(currentLine, currentLength, maxWidth, true));
        return result;
    }
    
private:
    std::string justifyLine(std::vector<std::string>& words, int charsLength, int maxWidth, bool isLastLine) {
        if (isLastLine || words.size() == 1) {
            std::string line = words[0];
            for (int i = 1; i < words.size(); i++) {
                line += " " + words[i];
            }
            line += std::string(maxWidth - line.length(), ' ');
            return line;
        }
        
        int totalSpaces = maxWidth - charsLength;
        int numGaps = words.size() - 1;
        int baseSpaces = totalSpaces / numGaps;
        int extraSpaces = totalSpaces % numGaps;
        
        std::string line = words[0];
        for (int i = 1; i < words.size(); i++) {
            int spacesToAdd = baseSpaces + (i <= extraSpaces ? 1 : 0);
            line += std::string(spacesToAdd, ' ') + words[i];
        }
        
        return line;
    }
};

// Function to input words from user
std::vector<std::string> inputWords() {
    std::vector<std::string> words;
    std::string inputLine;
    
    std::cout << "Enter words separated by spaces: ";
    std::getline(std::cin, inputLine);
    
    std::stringstream ss(inputLine);
    std::string word;
    while (ss >> word) {
        words.push_back(word);
    }
    
    return words;
}

// Function to input width from user
int inputMaxWidth() {
    int maxWidth;
    std::cout << "Enter maximum line width: ";
    std::cin >> maxWidth;
    return maxWidth;
}

// Function to display the result
void printResult(const std::vector<std::string>& result) {
    std::cout << "\nText justification result:\n";
    std::cout << "==================================================" << std::endl;
    for (const std::string& line : result) {
        std::cout << line << std::endl;
    }
    std::cout << "==================================================" << std::endl;
}

int main() {
    Solution solution;
    
    while (true) {
        std::cout << "\n=== Text Justification Program ===" << std::endl;
        std::cout << "1. Enter new text" << std::endl;
        std::cout << "2. Exit" << std::endl;
        std::cout << "Choose option: ";
        
        int choice;
        std::cin >> choice;
        std::cin.ignore(); // Clear buffer after number input
        
        if (choice == 2) {
            std::cout << "Exiting program..." << std::endl;
            break;
        }
        
        if (choice == 1) {
            // Get input from user
            std::vector<std::string> words = inputWords();
            int maxWidth = inputMaxWidth();
            
            // Check for words that are too long
            bool validInput = true;
            for (const std::string& word : words) {
                if (word.length() > maxWidth) {
                    std::cout << "Error: Word '" << word << "' is longer than maximum width (" << maxWidth << ")!" << std::endl;
                    validInput = false;
                    break;
                }
            }
            
            if (!validInput) {
                continue;
            }
            
            // Process and display result
            std::vector<std::string> result = solution.fullJustify(words, maxWidth);
            printResult(result);
            
            // Show original data
            std::cout << "\nOriginal words: ";
            for (const std::string& word : words) {
                std::cout << word << " ";
            }
            std::cout << "\nMaximum width: " << maxWidth << std::endl;
            
        } else {
            std::cout << "Invalid choice! Please try again." << std::endl;
        }
    }
    
    return 0;
}
