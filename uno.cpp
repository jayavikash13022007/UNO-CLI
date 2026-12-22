#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX

#include <cstdlib>
#include <ctime>
#include <cstring>
#include <iostream>
#include <limits>
#include <string>
#include <windows.h>

class Uno {
public:
    int botCount = 0;
    int wasteCardCount = 0;
    int deckCount = 48;
    int flowCount = 0;
    int flow = 0;
    int direction = 1;
    int botCard = 0;
    int firstIndex = 0;
    int secondIndex = 0;
    char currentCard[15]{};
    char cardColors[5] = "rgby";
    char deck[100][15] = {
        "Red 1", "Red 2", "Red 3", "Red 4", "Red 5", "Red 6", "Red 7", "Red 8",
        "Green 1", "Green 2", "Green 3", "Green 4", "Green 5", "Green 6", "Green 7", "Green 8",
        "Blue 1", "Blue 2", "Blue 3", "Blue 4", "Blue 5", "Blue 6", "Blue 7", "Blue 8",
        "Yellow 1", "Yellow 2", "Yellow 3", "Yellow 4", "Yellow 5", "Yellow 6", "Yellow 7", "Yellow 8",
        "Red Reverse", "Red Skip", "Red +2", "Green Reverse", "Green Skip", "Green +2",
        "Blue Reverse", "Blue Skip", "Blue +2", "Yellow Reverse", "Yellow Skip", "Yellow +2",
        "WILD", "WILD", "WILD +4", "WILD +4"
    };
    char hands[4][50][15]{};
    char shortHands[4][50][15]{};
    char wasteCards[100][15]{};
    char shortCard[15]{};
    char currentShort[15]{};
    char playerName[5]{};
    int handCounts[4]{};
    bool inputEnded = false;

    Uno() {
        std::cout << "\n*********************\n"
                     "*********UNO*********\n"
                     "*********************\n"
                     "Welcome to UNO!\n\n";

        while (botCount < 1) {
            std::cout << "Enter the Number of Bots you want to play with (MAX : 3) : ";
            if (!(std::cin >> botCount)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                botCount = 0;
            } else {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            if (botCount < 1) {
                std::cout << "\nInvalid Number Entered!!!\n\n";
            } else if (botCount > 3) {
                std::cout << "\nSince you have crossed the Maximum limit we have set it to 3\n";
                botCount = 3;
            }
        }

        ++botCount;
        flowCount = botCount * 1000;

        const int startingIndex = std::rand() % 32;
        std::strcpy(currentCard, deck[startingIndex]);
        makeCurrentShort();
        std::strcpy(wasteCards[wasteCardCount++], currentCard);
        removeDeckCard(startingIndex);

        for (int player = 0; player < botCount; ++player) {
            for (int card = 0; card < 7; ++card) {
                drawCard(player);
            }
        }

        Sleep(1000);
        std::cout << "\nLets Start the GAME!!!\n\n";
        Sleep(1000);
        std::cout << "Starting Card : " << currentCard << "\n\n";
    }

    bool drawCard(int player) {
        if (deckCount <= 0 && wasteCardCount > 0) {
            for (int i = 0; i < wasteCardCount && deckCount < 100; ++i) {
                std::strcpy(deck[deckCount++], wasteCards[i]);
            }
            wasteCardCount = 0;
        }
        if (deckCount <= 0) {
            return false;
        }
        const int index = std::rand() % deckCount;
        std::strcpy(hands[player][handCounts[player]++], deck[index]);
        makeShortHands();
        removeDeckCard(index);
        return true;
    }

    int userTurn() {
        std::cout << "User's Turn...\n\nYour Cards\n"
                     "**************************************************\n";
        for (int i = 0; i < handCounts[0]; ++i) {
            std::cout << hands[0][i] << " (" << shortHands[0][i] << ")";
            if ((i + 1) % 3 == 0 || i == handCounts[0] - 1) {
                std::cout << '\n';
            } else {
                std::cout << " | ";
            }
        }
        std::cout << "**************************************************\n"
                     "Options : Card Pick (p) | Uno Table (t)\n"
                     "**************************************************\n";
        userInput();
        return direction;
    }

    int botTurn() {
        const int actingPlayer = flow;
        const std::string botName = playerName;
        std::cout << botName << "'s Turn";
        Sleep(1000);
        for (int i = 0; i < 3; ++i) {
            std::cout << '.';
            Sleep(1000);
        }
        std::cout << '\n';

        botCard = 0;
        const int originalCount = handCounts[actingPlayer];
        for (int i = 0; i < handCounts[actingPlayer]; ++i) {
            std::strcpy(shortCard, shortHands[actingPlayer][i]);
            firstIndex = botCard;
            playCard(actingPlayer, i);
            secondIndex = botCard;
            if (firstIndex == secondIndex) {
                break;
            }
        }
        if (originalCount == handCounts[actingPlayer]) {
            if (drawCard(actingPlayer)) {
                std::cout << "\n" << botName << " has picked a card\n";
            } else {
                std::cout << "\nNo cards remain to draw.\n";
            }
        }
        return direction;
    }

    void userInput() {
        std::string input;
        char response = 'y';
        while (response != 'n') {
            response = 'y';
            std::cout << "Enter a Card : ";
            if (!std::getline(std::cin, input)) {
                inputEnded = true;
                return;
            }
            if (input.empty()) {
                std::cout << "\nPlease enter a card or option.\n\n";
                continue;
            }

            shortCard[0] = input[0];
            shortCard[1] = input.size() > 1 ? input[1] : '\0';
            shortCard[2] = '\0';
            if (shortCard[0] == 'w' && shortCard[1] != '+') {
                shortCard[1] = ' ';
            }

            bool found = false;
            const int cardsBeforePlay = handCounts[0];
            for (int i = 0; i < handCounts[0]; ++i) {
                if (std::strcmp(shortHands[0][i], shortCard) == 0) {
                    playCard(0, i);
                    found = true;
                    break;
                }
            }
            if (found) {
                if (handCounts[0] < cardsBeforePlay) {
                    response = 'n';
                }
                continue;
            }

            if (shortCard[0] == 'p') {
                bool hasPlayableCard = false;
                for (int i = 0; i < handCounts[0]; ++i) {
                    const char* card = shortHands[0][i];
                    if (card[0] == currentShort[0] || card[1] == currentShort[1] || card[0] == 'w') {
                        hasPlayableCard = true;
                        break;
                    }
                }
                if (hasPlayableCard) {
                    std::cout << "\nYou can't pick a card\n\n";
                } else {
                    if (!drawCard(0)) {
                        std::cout << "\nNo cards remain to draw. Your turn is passed.\n";
                        response = 'n';
                        continue;
                    }
                    std::cout << "\nYou have picked " << hands[0][handCounts[0] - 1] << "\n";
                    std::strcpy(shortCard, shortHands[0][handCounts[0] - 1]);
                    playCard(0, handCounts[0] - 1);
                    response = 'n';
                }
                continue;
            }

            if (shortCard[0] == 't') {
                std::cout << "\nUno Table\n*********\nUser - " << handCounts[0];
                for (int i = 1; i < botCount; ++i) {
                    std::cout << "\nBot" << i << " - " << handCounts[i];
                }
                std::cout << "\n*********\n\n";
                continue;
            }

            std::cout << "\nThis card is not in your deck\n\n";
        }
    }

    void makeShortHands() {
        for (int player = 0; player < botCount; ++player) {
            for (int card = 0; card < handCounts[player]; ++card) {
                makeShort(hands[player][card], shortHands[player][card]);
            }
        }
    }

    void makeCurrentShort() {
        makeShort(currentCard, currentShort);
    }

    static void makeShort(const char* card, char* result) {
        result[0] = static_cast<char>(card[0] + 32);
        int position = 0;
        while (card[position] != '\0' && card[position] != ' ') {
            ++position;
        }
        result[1] = card[position] == ' ' && card[position + 1] != '\0'
            ? (card[position + 1] > 64 ? static_cast<char>(card[position + 1] + 32) : card[position + 1])
            : ' ';
        result[2] = '\0';
    }

    void removeHandCard(int player, int index) {
        for (int i = index; i < handCounts[player] - 1; ++i) {
            std::strcpy(hands[player][i], hands[player][i + 1]);
            std::strcpy(shortHands[player][i], shortHands[player][i + 1]);
        }
        --handCounts[player];
    }

    void removeDeckCard(int index) {
        for (int i = index; i < deckCount - 1; ++i) {
            std::strcpy(deck[i], deck[i + 1]);
        }
        --deckCount;
    }

    void playCard(int player, int index) {
        if (shortCard[0] != currentShort[0] && shortCard[1] != currentShort[1] && shortCard[0] != 'w') {
            if (flow == 0) {
                std::cout << "\nPick another Card!\n\n";
            } else {
                ++botCard;
            }
            return;
        }

        std::cout << "\n" << playerName << " has played " << hands[player][index] << "\n";
        const bool currentIsWildColor = std::strcmp(currentCard, "Red") == 0 ||
                                        std::strcmp(currentCard, "Green") == 0 ||
                                        std::strcmp(currentCard, "Blue") == 0 ||
                                        std::strcmp(currentCard, "Yellow") == 0;
        if (!currentIsWildColor) {
            std::strcpy(wasteCards[wasteCardCount++], currentCard);
        }
        std::strcpy(currentCard, hands[player][index]);
        removeHandCard(player, index);
        makeCurrentShort();
        applyPower();
    }

    void applyPower() {
        if (currentShort[1] == 's') {
            flowCount += direction;
            nameNextPlayer();
            Sleep(1000);
            std::cout << "\n" << playerName << "'s move got skipped!\n";
        } else if (currentShort[1] == 'r') {
            direction = -direction;
            if (botCount == 2) {
                flowCount += direction;
            }
            Sleep(1000);
            std::cout << "\nTurn's got reversed!\n";
        } else if (currentShort[0] != 'w' && currentShort[1] == '+') {
            flowCount += direction;
            nameNextPlayer();
            Sleep(1000);
            std::cout << "\n" << playerName << " has drawn 2 cards!\n";
            for (int i = 0; i < 2; ++i) {
                drawCard(((flowCount % botCount) + botCount) % botCount);
            }
        } else if (std::strcmp(currentShort, "w ") == 0) {
            chooseColor();
        } else if (std::strcmp(currentShort, "w+") == 0) {
            chooseColor();
            flowCount += direction;
            nameNextPlayer();
            Sleep(1000);
            std::cout << "\n" << playerName << " has drawn 4 cards!\n";
            for (int i = 0; i < 4; ++i) {
                drawCard(((flowCount % botCount) + botCount) % botCount);
            }
        }
    }

    void nameNextPlayer() {
        flow = ((flowCount % botCount) + botCount) % botCount;
        if (flow == 0) {
            std::strcpy(playerName, "User");
        } else {
            std::strcpy(playerName, "Bot");
            playerName[3] = static_cast<char>(flow + '0');
            playerName[4] = '\0';
        }
    }

    void chooseColor() {
        char color = 'r';
        if (flow == 0) {
            std::cout << "\nEnter a Colour (r,g,b,y) : ";
            std::cin >> color;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (std::strchr(cardColors, color) == nullptr) {
                color = 'y';
            }
        } else {
            color = cardColors[std::rand() % 4];
        }
        switch (color) {
            case 'r': std::strcpy(currentCard, "Red"); break;
            case 'g': std::strcpy(currentCard, "Green"); break;
            case 'b': std::strcpy(currentCard, "Blue"); break;
            default:  std::strcpy(currentCard, "Yellow"); break;
        }
        makeCurrentShort();
    }
};

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    Uno game;

    while (true) {
        game.flow = ((game.flowCount % game.botCount) + game.botCount) % game.botCount;
        game.nameNextPlayer();

        const int activePlayer = game.flow;
        const std::string activeName = game.playerName;
        const int cardsBeforeTurn = game.handCounts[activePlayer];

        if (activePlayer == 0) {
            game.userTurn();
        } else {
            game.botTurn();
        }
        if (game.inputEnded) {
            break;
        }

        if (game.handCounts[activePlayer] == 1) {
            Sleep(1000);
            std::cout << "\nUNO!!! " << activeName
                      << ", you're down to your last card!\n\n";
        }
        if (game.handCounts[activePlayer] == 0) {
            Sleep(1000);
            std::cout << "\nVictory is yours " << activeName
                      << "! You've outplayed everyone!\n\n";
            break;
        }

        static int emptyDeckPasses = 0;
        if (game.deckCount == 0 && game.wasteCardCount == 0 &&
            game.handCounts[activePlayer] == cardsBeforeTurn) {
            if (++emptyDeckPasses >= game.botCount) {
                std::cout << "No cards remain and no player can move. The game is a draw.\n";
                break;
            }
        } else {
            emptyDeckPasses = 0;
        }

        Sleep(1000);
        std::cout << "\nCurrent Card : " << game.currentCard << "\n\n";
        if (game.deckCount < 5) {
            for (int i = 0; i < game.wasteCardCount && game.deckCount < 100; ++i) {
                std::strcpy(game.deck[game.deckCount++], game.wasteCards[i]);
            }
            game.wasteCardCount = 0;
            std::cout << "Reshuffling Deck...\n\n";
        }
        game.flowCount += game.direction;
    }
    return 0;
}
