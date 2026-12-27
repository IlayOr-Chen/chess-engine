#pragma once

#include "Board.h"
#include <string>

class Board;

class Piece
{
private:
	std::string _place;
	int _color;
	char _type;

public:
	// Constructor
	Piece(const std::string place, const int color, const char type);

	// Destructor
	virtual ~Piece();

	// Getters
	std::string getPlace() const;
	int getColor() const;
	char getType() const;

	// Setters
	void setPlace(const std::string place);
	void setColor(const int color);
	void setType(const char type);

	// Methods
	virtual int move(const std::string place, Board* b) = 0;
};