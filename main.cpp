#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <ctime>
#include <cstdlib>

using namespace std;

enum class Color : uint8_t {
    Heart = 0,
    Diamond,
    Spade,
    Club,
    Number
};

void Print(Color color) {
    switch (color) {
    case Color::Heart: cout << "Heart"; break;
    case Color::Diamond: cout << "Diamond"; break;
    case Color::Spade: cout << "Spade"; break;
    case Color::Club: cout << "Club"; break;
    default: cout << "none";
    }
}

enum class Value : uint8_t {
    Two = 0, Three, Four, Five, Six, Seven, Eight, Nine, Ten,
    Jack, Queen, King, Ace, Number
};

void Print(Value value) {
    switch (value) {
    case Value::Two: cout << "Two"; break;
    case Value::Three: cout << "Three"; break;
    case Value::Four: cout << "Four"; break;
    case Value::Five: cout << "Five"; break;
    case Value::Six: cout << "Six"; break;
    case Value::Seven: cout << "Seven"; break;
    case Value::Eight: cout << "Eight"; break;
    case Value::Nine: cout << "Nine"; break;
    case Value::Ten: cout << "Ten"; break;
    case Value::Jack: cout << "Jack"; break;
    case Value::Queen: cout << "Queen"; break;
    case Value::King: cout << "King"; break;
    case Value::Ace: cout << "Ace"; break;
    default: cout << "none";
    }
}

class Card {
public:
    Card() = default;
    Card(Color color, Value value) : m_color(color), m_value(value) {}

    void PrintCard() const {
        Print(m_color);
        cout << " ";
        Print(m_value);
    }

    Value GetValue() const { return m_value; }
    Color GetColor() const { return m_color; }

private:
    Color m_color = Color::Heart;
    Value m_value = Value::Two;
};

class Deck {
public:
    Deck() { Initialize(); }

    void Initialize() {
        int index = 0;
        for (int i = 0; i < static_cast<int>(Color::Number); ++i) {
            for (int j = 0; j < static_cast<int>(Value::Number); ++j) {
                m_cards[index] = Card(static_cast<Color>(i), static_cast<Value>(j));
                ++index;
            }
        }
        m_size = index;
    }

    void Shuffle() {
        srand(static_cast<unsigned>(time(0)));
        for (int i = 0; i < m_size; ++i) {
            int index = rand() % m_size;
            swap(m_cards[i], m_cards[index]);
        }
    }

    Card Deal() {
        return m_cards[--m_size];
    }

    int GetSize() const { return m_size; }

private:
    Card m_cards[52];
    int m_size = 0;
};

class Player {
public:
    void ReceiveCard(const Card& card) { m_hand.push_back(card); }

    void PrintHand() const {
        for (const auto& card : m_hand) {
            card.PrintCard();
            cout << " | ";
        }
        cout << endl;
    }

    
    vector<Value> GetSortedValues() const {
        vector<Value> values;
        for (const auto& card : m_hand) {
            values.push_back(card.GetValue());
        }
        sort(values.begin(), values.end(), greater<Value>());
        return values;
    }

    bool HasPair() const { return CountOfAKind(2) == 1; }
    bool HasTwoPairs() const { return CountOfAKind(2) == 2; }
    bool HasThreeOfAKind() const { return CountOfAKind(3) == 1; }
    bool HasFourOfAKind() const { return CountOfAKind(4) == 1; }
    bool HasFullHouse() const { return HasThreeOfAKind() && HasPair(); }
    bool HasFlush() const { return GetSuitCount() >= 5; }
    bool HasStraight() const { return CheckStraight(); }
    bool HasStraightFlush() const { return HasFlush() && CheckStraight(); }
    bool HasRoyalFlush() const { return HasFlush() && CheckRoyalStraight(); }

private:
    vector<Card> m_hand;

    int CountOfAKind(int count) const {
        map<Value, int> valueCount;
        for (const auto& card : m_hand) {
            valueCount[card.GetValue()]++;
        }
        int matchingCount = 0;
        for (const auto& pair : valueCount) {
            if (pair.second == count) matchingCount++;
        }
        return matchingCount;
    }

    int GetSuitCount() const {
        map<Color, int> colorCount;
        for (const auto& card : m_hand) {
            colorCount[card.GetColor()]++;
        }
        return colorCount.size();
    }

    bool CheckStraight() const {
        vector<Value> values = GetSortedValues();
        for (size_t i = 1; i < values.size(); ++i) {
            if (static_cast<int>(values[i]) != static_cast<int>(values[i - 1]) - 1) {
                return false;
            }
        }
        return true;
    }

    bool CheckRoyalStraight() const {
        return GetSortedValues() == vector<Value>{Value::Ace, Value::King, Value::Queen, Value::Jack, Value::Ten};
    }
};

int GetHandRank(const Player& player) {
    if (player.HasRoyalFlush()) return 10;
    if (player.HasStraightFlush()) return 9;
    if (player.HasFourOfAKind()) return 8;
    if (player.HasFullHouse()) return 7;
    if (player.HasFlush()) return 6;
    if (player.HasStraight()) return 5;
    if (player.HasThreeOfAKind()) return 4;
    if (player.HasTwoPairs()) return 3;
    if (player.HasPair()) return 2;
    return 1; 
}


int CompareHands(const Player& p1, const Player& p2) {
    
    int p1Rank = GetHandRank(p1);
    int p2Rank = GetHandRank(p2);

    if (p1Rank != p2Rank) return p1Rank > p2Rank ? 1 : -1;

    
    std::vector<Value> p1Values = p1.GetSortedValues();
    std::vector<Value> p2Values = p2.GetSortedValues();

    for (int i = 0; i < static_cast<int>(p1Values.size()); ++i) {
        if (p1Values[i] != p2Values[i]) {
            return p1Values[i] > p2Values[i] ? 1 : -1;
        }
    }
    return 0;  
}

int main() {
    Deck deck;
    deck.Shuffle();

    Player player;
    Player computer;

    for (int i = 0; i < 5; ++i) {
        player.ReceiveCard(deck.Deal());
        computer.ReceiveCard(deck.Deal());
    }

    cout << "Player's Hand: ";
    player.PrintHand();
    cout << "Computer's Hand: ";
    computer.PrintHand();

    int result = CompareHands(player, computer);
    if (result > 0) {
        cout << "Player wins!" << endl;
    }
    else if (result < 0) {
        cout << "Computer wins!" << endl;
    }
    else {
        cout << "It's a tie!" << endl;
    }

    return 0;
}
