//Jose Miguel Acuna
//Collection class - manages all the cards and saves/loads them
#pragma once  //stops this header from being included twice
#include "Card.h"
#include <vector>

class Collection
{
private:
	vector<Card> cards;   //all the cards in the collection (vector grows as cards are added)
	string fileName;      //the text file the collection is saved to

public:
	Collection(string fileName);

	void addCard(Card card);
	bool deleteCard(int index);
	void displayAll() const;
	void displaySummary() const;
	int getSize() const;

	//file input/output - return false if the file could not be opened
	bool loadFromFile();
	bool saveToFile() const;
};
