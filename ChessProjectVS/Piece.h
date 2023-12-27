#pragma once

#include "Board.h"
#include "Utils.h"
#include <string>

using namespace std;

class Utils;
class Board;

class Piece
{
private:
	string _place;
	int _color;
	char _type;

public:
	// Constructor
	Piece(const string place, const int color, const char type);

	// Destructor
	virtual ~Piece();

	// Getters
	string getPlace() const;
	int getColor() const;
	char getType() const;

	// Setters
	void setPlace(const string place);
	void setColor(const int color);
	void setType(const char type);

	// Methods
	virtual int move(const string place, Board* b) = 0;
};