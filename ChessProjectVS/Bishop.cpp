#include "Bishop.h"

Bishop::Bishop(const string place, const int color, const char type) : Piece(place, color, type) {}

Bishop::~Bishop() {}

int Bishop::move(const string place, Board* b)
{
	return 0;
}
