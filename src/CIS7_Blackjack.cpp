/*
 * Case 4 - Casino Blackjack
 * Student: Berenice Calvario
 * Course: CIS-7 Discrete Structures
 * Description: Console version of Blackjack using concepts from Gaddis Chapters 9-12.
 * No classes are used. Structures only store data and do not contain functions.
 */

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <fstream>
#include <string>
#include <algorithm>
#include <random>
#include <vector>
#include <cctype>

using namespace std;

const int DECK_SIZE = 52;
const int MAX_HAND = 52;
const int NAME_SIZE = 31;
const int SUIT_SIZE = 10;
const int RANK_SIZE = 6;
const int FILE_NAME_SIZE = 30;

struct Card
{
    char suit[SUIT_SIZE];
    char rank[RANK_SIZE];
    int value;
};

struct Player
{
    char name[NAME_SIZE];
    Card *hand;
    int cardCount;
    int score;
    int wins;
    int losses;
    int pushes;
};

struct GameStats
{
    char playerName[NAME_SIZE];
    int wins;
    int losses;
    int pushes;
    int rounds;
};

void showIntro();
void showMenu();
void clearInput();
void getPlayerName(Player &player);
Card *createDeck(int size);
void fillDeck(Card *deck, int size);
void shuffleDeck(Card *deck, int size);
void swapCards(Card *a, Card *b);
void showDeck(Card *deck, int size);
void initializePlayer(Player &player);
void deletePlayerHand(Player &player);
void resetHand(Player &player);
void dealCard(Card *deck, int &deckPos, Player &player);
void showCard(const Card &card);
void showHand(const Player &player, bool hideFirst);
int calculateScore(Card *hand, int count);
bool hasBlackjack(const Player &player);
bool playerTurn(Card *deck, int &deckPos, Player &player, const Player &dealer);
void showProbabilities(const Player &player, const Player &dealer, bool noDealerBlackjack);
void dealerTurn(Card *deck, int &deckPos, Player &dealer);
int decideWinner(Player &player, Player &dealer);
void updateRecord(Player &player, int result);
void playRound(Player &player, Player &dealer, Card *deck, int size);
void saveStatsBinary(const GameStats &stats, const char fileName[]);
bool loadStatsBinary(GameStats &stats, const char fileName[]);
void showStatsFromFile(const char fileName[]);
void copyStatsFromPlayer(GameStats &stats, const Player &player);
void showRules();
void pauseScreen();
int getMenuChoice();
char getHitOrStand();

int main()
{
    srand(static_cast<unsigned int>(time(0)));

    char fileName[FILE_NAME_SIZE] = "cis7_blackjack_stats.dat";
    Player player;
    Player dealer;
    GameStats stats;
    bool running = true;
    int choice;

    initializePlayer(player);
    initializePlayer(dealer);
    strcpy(dealer.name, "Dealer");

    showIntro();
    getPlayerName(player);

    if (loadStatsBinary(stats, fileName))
    {
        if (strcmp(stats.playerName, player.name) == 0)
        {
            player.wins = stats.wins;
            player.losses = stats.losses;
            player.pushes = stats.pushes;
            cout << "Previous stats loaded for " << player.name << ".\n";
        }
    }

    while (running)
    {
        showMenu();
        choice = getMenuChoice();

        if (choice == 1)
        {
            Card *deck = createDeck(DECK_SIZE);
            fillDeck(deck, DECK_SIZE);
            shuffleDeck(deck, DECK_SIZE);
            playRound(player, dealer, deck, DECK_SIZE);
            copyStatsFromPlayer(stats, player);
            saveStatsBinary(stats, fileName);
            delete [] deck;
            pauseScreen();
        }
        else if (choice == 2)
        {
            showRules();
            pauseScreen();
        }
        else if (choice == 3)
        {
            showStatsFromFile(fileName);
            pauseScreen();
        }
        else if (choice == 4)
        {
            cout << "Current session record for " << player.name << ":\n";
            cout << "Wins: " << player.wins << endl;
            cout << "Losses: " << player.losses << endl;
            cout << "Pushes: " << player.pushes << endl;
            pauseScreen();
        }
        else if (choice == 0)
        {
            copyStatsFromPlayer(stats, player);
            saveStatsBinary(stats, fileName);
            cout << "Stats saved. Thank you for playing Blackjack!\n";
            running = false;
        }
        else
        {
            cout << "Invalid menu option. Please try again.\n";
        }
    }

    deletePlayerHand(player);
    deletePlayerHand(dealer);

    return 0;
}

void showIntro()
{
    cout << "============================================\n";
    cout << "        CIS-7: BLACKJACK / 21 GAME      \n";
    cout << "============================================\n";
    cout << "This project uses structures, arrays, pointers,\n";
    cout << "dynamic memory, functions, char arrays, strings,\n";
    cout << "and binary file input/output.\n\n";
}

void showMenu()
{
    cout << "\n============== MAIN MENU ==============\n";
    cout << "1. Play Blackjack\n";
    cout << "2. Read Rules\n";
    cout << "3. Show Saved Stats From Binary File\n";
    cout << "4. Show Current Session Stats\n";
    cout << "0. Exit\n";
    cout << "Choose an option: ";
}

void clearInput()
{
    cin.clear();
    cin.ignore(1000, '\n');
}

void getPlayerName(Player &player)
{
    string tempName;
    cout << "Enter your first name: ";
    getline(cin, tempName);

    if (tempName.length() == 0)
    {
        tempName = "Player";
    }

    strncpy(player.name, tempName.c_str(), NAME_SIZE - 1);
    player.name[NAME_SIZE - 1] = '\0';
}

Card *createDeck(int size)
{
    Card *deck = new Card[size];
    return deck;
}

void fillDeck(Card *deck, int size)
{
    const char suits[4][SUIT_SIZE] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    const char ranks[13][RANK_SIZE] = {"A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
    int values[13] = {11, 2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10};
    int index = 0;

    for (int s = 0; s < 4; s++)
    {
        for (int r = 0; r < 13; r++)
        {
            if (index < size)
            {
                strcpy(deck[index].suit, suits[s]);
                strcpy(deck[index].rank, ranks[r]);
                deck[index].value = values[r];
                index++;
            }
        }
    }
}

void shuffleDeck(Card *deck, int size)
{
    static mt19937 generator(random_device{}());
    shuffle(deck, deck + size, generator);
}

void swapCards(Card *a, Card *b)
{
    Card temp = *a;
    *a = *b;
    *b = temp;
}

void showDeck(Card *deck, int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << setw(2) << i + 1 << ". ";
        showCard(deck[i]);
        cout << endl;
    }
}

void initializePlayer(Player &player)
{
    strcpy(player.name, "Player");
    player.hand = new Card[MAX_HAND];
    player.cardCount = 0;
    player.score = 0;
    player.wins = 0;
    player.losses = 0;
    player.pushes = 0;
}

void deletePlayerHand(Player &player)
{
    delete [] player.hand;
    player.hand = 0;
}

void resetHand(Player &player)
{
    player.cardCount = 0;
    player.score = 0;
}

void dealCard(Card *deck, int &deckPos, Player &player)
{
    if (deckPos < DECK_SIZE && player.cardCount < MAX_HAND)
    {
        player.hand[player.cardCount] = *(deck + deckPos);
        player.cardCount++;
        deckPos++;
        player.score = calculateScore(player.hand, player.cardCount);
    }
}

void showCard(const Card &card)
{
    cout << card.rank << " of " << card.suit;
}

void showHand(const Player &player, bool hideFirst)
{
    cout << player.name << "'s hand:\n";
    for (int i = 0; i < player.cardCount; i++)
    {
        cout << "  Card " << i + 1 << ": ";
        if (hideFirst && i == 0)
        {
            cout << "[Hidden Card]";
        }
        else
        {
            showCard(player.hand[i]);
        }
        cout << endl;
    }

    if (!hideFirst)
    {
        cout << "  Score: " << player.score << endl;
    }
}

int calculateScore(Card *hand, int count)
{
    int total = 0;
    int aceCount = 0;

    for (int i = 0; i < count; i++)
    {
        total += hand[i].value;
        if (strcmp(hand[i].rank, "A") == 0)
        {
            aceCount++;
        }
    }

    while (total > 21 && aceCount > 0)
    {
        total -= 10;
        aceCount--;
    }

    return total;
}

bool hasBlackjack(const Player &player)
{
    return player.cardCount == 2 && player.score == 21;
}

// Estimate conditional winning probabilities using random completions of
// the unseen deck, without reading the actual dealer hole card or deck order.
void showProbabilities(const Player &player, const Player &dealer,
                       bool noDealerBlackjack)
{
    const int TRIALS = 20000;
    static mt19937 generator(random_device{}());
    Card fullDeck[DECK_SIZE];
    fillDeck(fullDeck, DECK_SIZE);
    vector<Card> unseen;
    for (const Card &card : fullDeck)
    {
        bool visible = strcmp(card.rank, dealer.hand[1].rank) == 0 &&
                       strcmp(card.suit, dealer.hand[1].suit) == 0;
        for (int i = 0; i < player.cardCount; i++)
            if (strcmp(card.rank, player.hand[i].rank) == 0 &&
                strcmp(card.suit, player.hand[i].suit) == 0)
                visible = true;
        if (!visible) unseen.push_back(card);
    }

    int standWins = 0, hitWins = 0;
    int accepted = 0;
    bool canHit = player.score < 21;
    while (accepted < TRIALS)
    {
        shuffle(unseen.begin(), unseen.end(), generator);
        Card dealerCards[MAX_HAND];
        dealerCards[0] = unseen[0];
        dealerCards[1] = dealer.hand[1];
        bool dealerNatural = calculateScore(dealerCards, 2) == 21;
        if (noDealerBlackjack && dealerNatural) continue;
        accepted++;

        // Compare standing now with taking exactly one card and then standing.
        for (int action = 0; action <= (canHit ? 1 : 0); action++)
        {
            Card playerCards[MAX_HAND];
            copy(player.hand, player.hand + player.cardCount, playerCards);
            int count = player.cardCount, pos = 1, dealerCount = 2;
            bool playerNatural = count == 2 && player.score == 21;
            if (action == 1 && !dealerNatural)
                playerCards[count++] = unseen[pos++];
            int playerScore = calculateScore(playerCards, count);
            bool win = false;
            if (playerNatural || dealerNatural)
                win = playerNatural && !dealerNatural;
            else if (playerScore <= 21)
            {
                int dealerScore = calculateScore(dealerCards, dealerCount);
                while (dealerScore < 17)
                {
                    dealerCards[dealerCount++] = unseen[pos++];
                    dealerScore = calculateScore(dealerCards, dealerCount);
                }
                win = dealerScore > 21 || playerScore > dealerScore;
            }
            if (win && action == 0) standWins++;
            if (win && action == 1) hitWins++;
        }
    }
    cout << fixed << setprecision(2);
    cout << "Estimated win probability if standing now: "
         << 100.0 * standWins / TRIALS << "%\n";
    if (canHit)
        cout << "Estimated win probability if hitting once, then standing: "
             << 100.0 * hitWins / TRIALS << "%\n";
    cout << "(20,000 simulated outcomes; ties are not wins.)\n";
}

bool playerTurn(Card *deck, int &deckPos, Player &player, const Player &dealer)
{
    bool keepPlaying = true;
    char choice;

    while (keepPlaying && player.score < 21)
    {
        showHand(player, false);
        cout << "Before hit / decision:\n";
        showProbabilities(player, dealer, true);
        choice = getHitOrStand();

        if (choice == 'H')
        {
            dealCard(deck, deckPos, player);
            cout << "You drew: ";
            showCard(player.hand[player.cardCount - 1]);
            cout << endl;
            cout << "After hit:\n";
            showHand(player, false);
            showProbabilities(player, dealer, true);
        }
        else if (choice == 'S')
        {
            keepPlaying = false;
        }
        else
        {
            cout << "Invalid choice. Please enter H or S.\n";
        }
    }

    showHand(player, false);

    if (player.score > 21)
    {
        cout << "You busted! Your score is over 21.\n";
        return false;
    }

    return true;
}

void dealerTurn(Card *deck, int &deckPos, Player &dealer)
{
    cout << "\nDealer reveals hand.\n";
    showHand(dealer, false);

    while (dealer.score < 17)
    {
        cout << "Dealer hits.\n";
        dealCard(deck, deckPos, dealer);
        cout << "Dealer drew: ";
        showCard(dealer.hand[dealer.cardCount - 1]);
        cout << endl;
        showHand(dealer, false);
    }

    if (dealer.score >= 17 && dealer.score <= 21)
    {
        cout << "Dealer stands.\n";
    }
    else if (dealer.score > 21)
    {
        cout << "Dealer busted!\n";
    }
}

int decideWinner(Player &player, Player &dealer)
{
    if (player.score > 21)
    {
        return -1;
    }
    if (dealer.score > 21)
    {
        return 1;
    }
    if (player.score > dealer.score)
    {
        return 1;
    }
    if (player.score < dealer.score)
    {
        return -1;
    }
    return 0;
}

void updateRecord(Player &player, int result)
{
    if (result == 1)
    {
        player.wins++;
        cout << "Result: You win this round!\n";
    }
    else if (result == -1)
    {
        player.losses++;
        cout << "Result: Dealer wins this round.\n";
    }
    else
    {
        player.pushes++;
        cout << "Result: Push. It is a tie.\n";
    }
}

void playRound(Player &player, Player &dealer, Card *deck, int size)
{
    int deckPos = 0;
    int result = 0;
    bool playerSafe;

    resetHand(player);
    resetHand(dealer);

    cout << "\nStarting a new round of Blackjack...\n";

    dealCard(deck, deckPos, player);
    dealCard(deck, deckPos, dealer);
    dealCard(deck, deckPos, player);
    dealCard(deck, deckPos, dealer);

    showHand(dealer, true);
    cout << endl;
    showHand(player, false);

    cout << "Initial hand probabilities:\n";
    showProbabilities(player, dealer, false);

    if (hasBlackjack(player) && hasBlackjack(dealer))
    {
        cout << "Both player and dealer have Blackjack.\n";
        result = 0;
    }
    else if (hasBlackjack(player))
    {
        cout << "Blackjack! You have 21 with two cards.\n";
        result = 1;
    }
    else if (hasBlackjack(dealer))
    {
        cout << "Dealer has Blackjack.\n";
        showHand(dealer, false);
        result = -1;
    }
    else
    {
        playerSafe = playerTurn(deck, deckPos, player, dealer);
        if (playerSafe)
        {
            dealerTurn(deck, deckPos, dealer);
        }
        result = decideWinner(player, dealer);
    }

    cout << "\nFinal dealer hand:\n";
    showHand(dealer, false);
    updateRecord(player, result);
    cout << "\nCurrent Record: " << player.wins << " W, "
         << player.losses << " L, " << player.pushes << " Pushes\n";
}

void saveStatsBinary(const GameStats &stats, const char fileName[])
{
    ofstream outFile(fileName, ios::binary);

    if (outFile)
    {
        outFile.write(reinterpret_cast<const char *>(&stats), sizeof(stats));
        outFile.close();
    }
    else
    {
        cout << "Error: Could not save binary stats file.\n";
    }
}

bool loadStatsBinary(GameStats &stats, const char fileName[])
{
    ifstream inFile(fileName, ios::binary);

    if (inFile)
    {
        inFile.read(reinterpret_cast<char *>(&stats), sizeof(stats));
        inFile.close();
        return true;
    }
    return false;
}

void showStatsFromFile(const char fileName[])
{
    GameStats stats;

    if (loadStatsBinary(stats, fileName))
    {
        cout << "\n========== SAVED BINARY FILE STATS ==========\n";
        cout << "Player Name: " << stats.playerName << endl;
        cout << "Wins: " << stats.wins << endl;
        cout << "Losses: " << stats.losses << endl;
        cout << "Pushes: " << stats.pushes << endl;
        cout << "Rounds: " << stats.rounds << endl;
    }
    else
    {
        cout << "No saved stats file exists yet. Play a round first.\n";
    }
}

void copyStatsFromPlayer(GameStats &stats, const Player &player)
{
    strcpy(stats.playerName, player.name);
    stats.wins = player.wins;
    stats.losses = player.losses;
    stats.pushes = player.pushes;
    stats.rounds = player.wins + player.losses + player.pushes;
}

void showRules()
{
    cout << "\n================ BLACKJACK RULES ================\n";
    cout << "Blackjack is a well-known card game also called 21.\n";
    cout << "The goal is to get a hand value closer to 21 than the dealer.\n";
    cout << "Number cards count as their number value.\n";
    cout << "Jacks, Queens, and Kings count as 10.\n";
    cout << "Aces can count as 11 or 1, whichever helps the hand more.\n";
    cout << "The player starts with two cards and chooses Hit or Stand.\n";
    cout << "Hit means the player takes another card.\n";
    cout << "Stand means the player keeps the current hand.\n";
    cout << "If the score goes above 21, the player busts and loses.\n";
    cout << "The dealer must hit until reaching at least 17.\n";
    cout << "If both scores are equal, the round is a push or tie.\n";
    cout << "This console version uses one standard 52-card deck.\n";
}

void pauseScreen()
{
    cout << "\nPress ENTER to continue...";
    cin.ignore(1000, '\n');
}

int getMenuChoice()
{
    int choice;
    cin >> choice;

    if (cin.fail())
    {
        if (cin.eof()) return 0;
        clearInput();
        return -1;
    }

    cin.ignore(1000, '\n');
    return choice;
}

char getHitOrStand()
{
    char choice;
    cout << "Hit or Stand? Enter H or S: ";
    if (!(cin >> choice)) return 'S';
    cin.ignore(1000, '\n');
    choice = toupper(choice);
    return choice;
}
