//Jose Miguel Acuna
//CardKeeper - a trading card collection manager
#include "Collection.h"

//input helper functions (defined below main)
int getInt(string prompt, int low, int high);
double getDouble(string prompt);
string getLine(string prompt);
Card enterCard();

int main()
{
	Collection myCards("collection.txt");

	//load the saved collection when the program starts
	int choice;

	if (myCards.loadFromFile()) cout << "Loaded " << myCards.getSize() << " cards from collection.txt" << endl;
	else cout << "No save file found. Starting a new collection." << endl;

	//main menu - repeats until the user picks 5
	do
	{
		cout << endl << "===== CardKeeper =====" << endl;
		cout << "1. Add a card" << endl;
		cout << "2. View collection" << endl;
		cout << "3. Delete a card" << endl;
		cout << "4. Collection summary" << endl;
		cout << "5. Save and exit" << endl;
		choice = getInt("Choose an option: ", 1, 5);
		cout << endl;

		if (choice == 1)
		{
			myCards.addCard(enterCard());
			cout << "Card added." << endl;
		}
		else if (choice == 2) myCards.displayAll();
		else if (choice == 3)
		{
			myCards.displayAll();
			if (myCards.getSize() > 0)
			{
				int num = getInt("Enter the # of the card to delete: ", 1, myCards.getSize());
				myCards.deleteCard(num - 1);
				cout << "Card deleted." << endl;
			}
		}
		else if (choice == 4) myCards.displaySummary();
	} while (choice != 5);

	//save everything before the program ends
	if (myCards.saveToFile()) cout << "Collection saved. Goodbye!" << endl;
	else cout << "Error: could not save the collection." << endl;

	return 0;
}

//keeps asking until the user types a whole number in range
int getInt(string prompt, int low, int high)
{
	int num;

	cout << prompt;
	//cin >> num fails if they type letters, so clear the error and throw away the bad line
	while (!(cin >> num) || num < low || num > high)
	{
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Invalid input. Enter a number from " << low << " to " << high << ": ";
	}
	cin.ignore(1000, '\n');   //removes the leftover Enter so getline works after this
	return num;
}

//same idea as getInt but for prices (no negatives)
double getDouble(string prompt)
{
	double num;

	cout << prompt;
	while (!(cin >> num) || num < 0)
	{
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Invalid input. Enter a price like 4.99: ";
	}
	cin.ignore(1000, '\n');
	return num;
}

//reads a full line so card names can have spaces
string getLine(string prompt)
{
	string text;

	cout << prompt;
	getline(cin, text);
	while (text == "")
	{
		cout << "This can't be blank: ";
		getline(cin, text);
	}
	return text;
}

//asks for every field of a new card and returns it
//the arrays turn the menu numbers into the text that gets saved
Card enterCard()
{
	string games[] = { "Pokemon", "Magic" };
	string conditions[] = { "Mint", "Near Mint", "Played", "Damaged" };

	int g = getInt("Game (1 = Pokemon, 2 = Magic): ", 1, 2);
	string name = getLine("Card name: ");
	string cardSet = getLine("Set: ");
	int c = getInt("Condition (1 = Mint, 2 = Near Mint, 3 = Played, 4 = Damaged): ", 1, 4);
	int quantity = getInt("Quantity: ", 1, 999);
	int foil = getInt("Foil/holo? (1 = Yes, 0 = No): ", 0, 1);
	double tcgPrice = getDouble("TCGplayer price: $");
	double ebayPrice = getDouble("eBay price: $");

	return Card(games[g - 1], name, cardSet, conditions[c - 1], quantity, foil == 1, tcgPrice, ebayPrice);
}
