//Jose Miguel Acuna
//Card class member functions
#include "Card.h"
#include <iomanip>

//default constructor - empty card
Card::Card()
{
	game = "";
	name = "";
	cardSet = "";
	condition = "";
	quantity = 0;
	foil = false;
	tcgPrice = 0.0;
	ebayPrice = 0.0;
}

//constructor that fills in every field
//this-> tells apart the member variable from the parameter with the same name
Card::Card(string game, string name, string cardSet, string condition, int quantity, bool foil, double tcgPrice, double ebayPrice)
{
	this->game = game;
	this->name = name;
	this->cardSet = cardSet;
	this->condition = condition;
	this->quantity = quantity;
	this->foil = foil;
	this->tcgPrice = tcgPrice;
	this->ebayPrice = ebayPrice;
}

//setters
void Card::setGame(string game) { this->game = game; }

void Card::setName(string name) { this->name = name; }

void Card::setCardSet(string cardSet) { this->cardSet = cardSet; }

void Card::setCondition(string condition) { this->condition = condition; }

void Card::setQuantity(int quantity) { this->quantity = quantity; }

void Card::setFoil(bool foil) { this->foil = foil; }

void Card::setTcgPrice(double tcgPrice) { this->tcgPrice = tcgPrice; }

void Card::setEbayPrice(double ebayPrice) { this->ebayPrice = ebayPrice; }

//getters
string Card::getGame() const { return game; }

string Card::getName() const { return name; }

string Card::getCardSet() const { return cardSet; }

string Card::getCondition() const { return condition; }

int Card::getQuantity() const { return quantity; }

bool Card::getFoil() const { return foil; }

double Card::getTcgPrice() const { return tcgPrice; }

double Card::getEbayPrice() const { return ebayPrice; }

//uses the TCGplayer price times how many copies
double Card::getValue() const { return tcgPrice * quantity; }

//prints the card on one line, setw lines up the columns with the table header
void Card::display() const
{
	cout << left << setw(10) << game << setw(26) << name << setw(20) << cardSet << setw(12) << condition
		<< setw(5) << quantity << setw(6) << (foil ? "Yes" : "No") << fixed << setprecision(2)
		<< "$" << setw(9) << tcgPrice << "$" << ebayPrice << endl;
}
