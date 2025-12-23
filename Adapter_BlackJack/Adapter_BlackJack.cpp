#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct IFormattable {
    virtual string format() const = 0;
    virtual ~IFormattable() = default;
};

void prettyPrint(const IFormattable& object) {
    cout << object.format() << endl;
}

class Card {
public:
    string name;
    Card(const string& n) : name(n) {}
};

class Deck {
    vector<Card> cards;
public:
    Deck() {
        cards.emplace_back("6♠");
        cards.emplace_back("7♥");
        cards.emplace_back("Q♦");
        cards.emplace_back("A♣");
    }

    const vector<Card>& getCards() const {
        return cards;
    }
};


class DeckClassAdapter : public Deck, public IFormattable {
public:
    string format() const override {
        string result = "[Deck | Class Adapter]\n";
        for (const auto& card : getCards()) {
            result += card.name + " ";
        }
        return result;
    }
};

class DeckObjectAdapter : public IFormattable {
    const Deck& deck;
public:
    DeckObjectAdapter(const Deck& d) : deck(d) {}

    string format() const override {
        string result = "[Deck | Object Adapter]\n";
        for (const auto& card : deck.getCards()) {
            result += card.name + " ";
        }
        return result;
    }
};

int main() {
    Deck deck;

    DeckClassAdapter classAdapter;
    DeckObjectAdapter objectAdapter(deck);

    cout << "Class adapter:\n";
    prettyPrint(classAdapter);

    cout << "\nObject adapter:\n";
    prettyPrint(objectAdapter);

    return 0;
}
