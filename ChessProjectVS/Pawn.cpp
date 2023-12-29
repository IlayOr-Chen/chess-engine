#include "Pawn.h"

Pawn::Pawn(const string place, const int color, const char type) : Piece(place, color, type) {}

Pawn::~Pawn() {}

int Pawn::move(const string place, Board* b)
{
	return 0;
}
