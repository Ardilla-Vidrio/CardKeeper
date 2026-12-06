//Jose Miguel Acuna
//Card class - stores the information for one trading card
#pragma once  //stops this header from being included twice
#include <iostream>
#include <string>
using namespace std;

class Card
{
private:
	//info about the card (kept private so only the get/set functions can change it)
	string game;
	string name;
	string cardSet;
	string condition;
	int quantity;
	bool foil;
	double tcgPrice;
	double ebayPrice;

public:
	//constructors
	Card();
	Card(string game, string name, string cardSet, string condition, int quantity, bool foil, double tcgPrice, double ebayPrice);

	//setters
	void setGame(string game);
	void setName(string name);
	void setCardSet(string cardSet);
	void setCondition(string condition);
	void setQuantity(int quantity);
	void setFoil(bool foil);
	void setTcgPrice(double tcgPrice);
	void setEbayPrice(double ebayPrice);

	//getters (const because they only read the card)
	string getGame() const;
	string getName() const;
	string getCardSet() const;
	string getCondition() const;
	int getQuantity() const;
	bool getFoil() const;
	double getTcgPrice() const;
	double getEbayPrice() const;

	double getValue() const;   //TCGplayer price * quantity
	void display() const;      //prints one row of the collection table
};
