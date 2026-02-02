
#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#include <string>
#include <iomanip>

class MemoryGame {
private:
    std::vector<std::string> cards;
    std::vector<bool> revealed;
    int pairs;
    int attempts;
    
public:
    MemoryGame(int size = 8) : pairs(size/2), attempts(0) {
        // Create pairs of cards
        std::vector<std::string> symbols = {
            "🐱", "🐶", "🐭", "🐹", "🐰", "🦊", "🐻", "🐼",
            "🐨", "🐯", "🦁", "🐮", "🐷", "🐸", "🐵", "🐔"
        };
        
        // Select symbols for the game
        for (int i = 0; i < pairs; i++) {
            cards.push_back(symbols[i]);
            cards.push_back(symbols[i]);
        }
        
        // Initialize revealed status
        revealed.resize(cards.size(), false);
        
        // Shuffle cards
        srand(time(0));
        std::random_shuffle(cards.begin(), cards.end());
    }
    
    void displayBoard() {
        std::cout << "\n   ";
        for (int i = 0; i < cards.size()/2; i++) {
            std::cout << std::setw(3) << i << " ";
        }
        std::cout << "\n";
        
        for (int i = 0; i < cards.size(); i++) {
            if (i % (cards.size()/2) == 0) {
                std::cout << i/(cards.size()/2) << " ";
            }
            
            if (revealed[i]) {
                std::cout << std::setw(3) << cards[i] << " ";
            } else {
                std::cout << std::setw(3) << "[" << i << "]" << " ";
            }
            
            if ((i + 1) % (cards.size()/2) == 0) {
                std::cout << "\n";
            }
        }
        std::cout << "\nAttempts: " << attempts << "\n";
    }
    
    bool selectCard(int position) {
        if (position < 0 || position >= cards.size()) {
            std::cout << "Invalid position!\n";
            return false;
        }
        
        if (revealed[position]) {
            std::cout << "Card already revealed!\n";
            return false;
        }
        
        revealed[position] = true;
        displayBoard();
        return true;
    }
    
    void hideCards(int pos1, int pos2) {
        revealed[pos1] = false;
        revealed[pos2] = false;
    }
    
    bool isMatch(int pos1, int pos2) {
        return cards[pos1] == cards[pos2];
    }
    
    bool isGameComplete() {
        for (bool r : revealed) {
            if (!r) return false;
        }
        return true;
    }
    
    void play() {
        std::cout << "=== MEMORY GAME ===\n";
        std::cout << "Find matching pairs of cards!\n";
        
        while (!isGameComplete()) {
            displayBoard();
            
            int pos1, pos2;
            std::cout << "\nEnter first card position: ";
            std::cin >> pos1;
            
            if (!selectCard(pos1)) continue;
            
            std::cout << "Enter second card position: ";
            std::cin >> pos2;
            
            if (!selectCard(pos2)) {
                revealed[pos1] = false;
                continue;
            }
            
            attempts++;
            
            if (isMatch(pos1, pos2)) {
                std::cout << "Match found!\n";
            } else {
                std::cout << "No match. Cards hidden.\n";
                // Show cards briefly
                std::cout << "Press Enter to continue...";
                std::cin.ignore();
                std::cin.get();
                hideCards(pos1, pos2);
            }
        }
        
        std::cout << "\n🎉 CONGRATULATIONS! 🎉\n";
        std::cout << "You completed the game in " << attempts << " attempts!\n";
    }
    
    int getScore() {
        return 1000 - (attempts * 10);
    }
};

int main() {
    int size;
    std::cout << "Enter number of cards (4-16, even number): ";
    std::cin >> size;
    
    if (size < 4 || size > 16 || size % 2 != 0) {
        std::cout << "Invalid size! Using default 8 cards.\n";
        size = 8;
    }
    
    MemoryGame game(size);
    game.play();
    
    return 0;
}

