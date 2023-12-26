#include "Piece.h"
#include "Utils.h"

/*
This function 
Input: 
Output: 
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

int Piece::move(const string place, Board& b)
{
	int ret = Utils::checkMove(this, place, b);

	if (ret < EMPTY_SOURCE || ret > SAME_SOURCE_DESTINATION)
	{
		string newPlace = "";

		newPlace += place[3] + place[4];
		this->setPlace(newPlace);
		b.MovePiece(place, this->getType());
	}
	return ret;
}