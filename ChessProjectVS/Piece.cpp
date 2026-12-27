#include "Piece.h"

using std::string;

/*
Constructor for base Piece class.
input: place - square string (e.g. "a1"), color - WHITE or BLACK, type - piece char.
output: none.
*/
Piece::Piece(const string place, const int color, const char type)
{
	this->setPlace(place);
	this->setColor(color);
	this->setType(type);
}

Piece::~Piece()
{
}

string Piece::getPlace() const
{
	return this->_place;
}

int Piece::getColor() const
{
	return this->_color;
}

char Piece::getType() const
{
	return this->_type;
}

void Piece::setPlace(const string place)
{
	this->_place = place;
}

void Piece::setColor(const int color)
{
	this->_color = color;
}

void Piece::setType(const char type)
{
	this->_type = type;
}