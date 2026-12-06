# CardKeeper

A C++ console program for tracking a trading card collection, made for **Pokémon** and **Magic: The Gathering** cards.
For each card it keeps the condition, quantity, foil/holo status, and two prices (TCGplayer and eBay). It also totals what the collection is worth.

**Author:** Jose Miguel Acuña
**Class:** COSC 1320, South Texas College, Fall 2026 (AI-Assisted Build Project)

![Viewing the collection](screenshots/view.png)

## Features

- **Add a card**: game, name, set, condition, quantity, foil/holo, TCGplayer price, eBay price
- **View the collection** as a numbered table
- **Delete a card** by its number
- **Collection summary**: card count and total value for Pokémon, Magic, and overall (uses TCGplayer prices)
- **Saves automatically** to `collection.txt` on exit and loads it back the next time the program starts
- **Input validation**: letters, numbers out of range, negative prices, and blank names are rejected instead of crashing the program

![Adding a card, with bad input rejected](screenshots/add.png)

## How it's built

| File | What it does |
|------|--------------|
| `Card.h` / `Card.cpp` | `Card` class: the data for one card, with getters/setters, `getValue()` and `display()` |
| `Collection.h` / `Collection.cpp` | `Collection` class: a `vector<Card>` plus add, delete, display, summary, and file save/load |
| `main.cpp` | Menu loop and input helper functions (`getInt`, `getDouble`, `getLine`, `enterCard`) |
| `collection.txt` | Sample save file |

### Save file format

Each card is one line, and the fields are separated by `|`:

```
Game|Name|Set|Condition|Quantity|Foil(1/0)|TCGplayer price|eBay price
Pokemon|Umbreon ex SIR #161|Prismatic Evo.|Near Mint|1|1|991|1195
```

At first the file used commas (CSV), but card names can contain commas, which split one field into two. Switching to `|` fixed it.

## How to run

**Visual Studio:** create an empty C++ project, add the five `.h`/`.cpp` files, put `collection.txt` in the project folder, then build and run (Ctrl+F5).

**g++:**

```
g++ -std=c++17 -o CardKeeper main.cpp Card.cpp Collection.cpp
./CardKeeper
```

## Ideas for the future

- Search and sort the collection (by name, set, or value)
- Edit a card without deleting it and re-adding it
- Pull current prices automatically instead of typing them in
