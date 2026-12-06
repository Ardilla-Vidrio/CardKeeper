//Jose Miguel Acuna
//Collection class member functions
#include "Collection.h"
#include <fstream>
#include <iomanip>

//stores the name of the save file
Collection::Collection(string fileName) { this->fileName = fileName; }

//adds a card to the end of the vector
void Collection::addCard(Card card) { cards.push_back(card); }

//removes the card at index (0-based), returns false if the index is out of range
bool Collection::deleteCard(int index)
{
	if (index < 0 || index >= (int)cards.size()) return false;
	cards.erase(cards.begin() + index);
	return true;
}

//prints every card as a numbered table
void Collection::displayAll() const
{
	if (cards.size() == 0)
	{
		cout << "Your collection is empty." << endl;
		return;
	}

	cout << left << setw(4) << "#" << setw(10) << "Game" << setw(26) << "Name" << setw(20) << "Set" << setw(12) << "Condition"
		<< setw(5) << "Qty" << setw(6) << "Foil" << setw(10) << "TCG" << "eBay" << endl;
	cout << string(100, '-') << endl;

	for (int i = 0; i < (int)cards.size(); i++)
	{
		cout << left << setw(4) << i + 1;
		cards[i].display();
	}
}

//adds up the card count and value for each game and for the whole collection
void Collection::displaySummary() const
{
	int totalCards = 0, pokemonCards = 0, magicCards = 0;
	double totalValue = 0.0, pokemonValue = 0.0, magicValue = 0.0;

	for (int i = 0; i < (int)cards.size(); i++)
	{
		totalCards += cards[i].getQuantity();
		totalValue += cards[i].getValue();

		if (cards[i].getGame() == "Pokemon")
		{
			pokemonCards += cards[i].getQuantity();
			pokemonValue += cards[i].getValue();
		}
		else if (cards[i].getGame() == "Magic")
		{
			magicCards += cards[i].getQuantity();
			magicValue += cards[i].getValue();
		}
	}

	cout << fixed << setprecision(2);
	cout << "Collection Summary (TCGplayer prices)" << endl;
	cout << "-------------------------------------" << endl;
	cout << "Pokemon: " << pokemonCards << " cards, $" << pokemonValue << endl;
	cout << "Magic:   " << magicCards << " cards, $" << magicValue << endl;
	cout << "Total:   " << totalCards << " cards, $" << totalValue << endl;
}

int Collection::getSize() const { return (int)cards.size(); }

//each card is one line, with | between fields so names can have spaces and commas
bool Collection::loadFromFile()
{
	ifstream inFile(fileName);
	if (!inFile) return false;

	//read every field as text first, then convert the numbers with stoi/stod
	string game, name, cardSet, condition, qty, foil, tcg, ebay;

	while (getline(inFile, game, '|') && getline(inFile, name, '|') && getline(inFile, cardSet, '|')
		&& getline(inFile, condition, '|') && getline(inFile, qty, '|') && getline(inFile, foil, '|')
		&& getline(inFile, tcg, '|') && getline(inFile, ebay))
	{
		//the last field (ebay) has no | after it, so getline reads it to the end of the line
		cards.push_back(Card(game, name, cardSet, condition, stoi(qty), foil == "1", stod(tcg), stod(ebay)));
	}

	inFile.close();
	return true;
}

//writes every card back to the file in the same | format loadFromFile reads
bool Collection::saveToFile() const
{
	ofstream outFile(fileName);
	if (!outFile) return false;

	for (int i = 0; i < (int)cards.size(); i++)
	{
		outFile << cards[i].getGame() << "|" << cards[i].getName() << "|" << cards[i].getCardSet() << "|"
			<< cards[i].getCondition() << "|" << cards[i].getQuantity() << "|" << cards[i].getFoil() << "|"
			<< cards[i].getTcgPrice() << "|" << cards[i].getEbayPrice() << endl;
	}

	outFile.close();
	return true;
}
