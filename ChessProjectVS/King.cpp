#include "King.h"

King::King(const string place, const int color, const char type) : Piece(place, color, type), _onThreat(false), _hasMoved(false) {}

King::~King() {}

void King::castle() {}

int King::move(const string place, Board& b)
{
	int ret = Utils::checkMoveInput(place, b);
	int srcCol = place[0] - 'a', srcRow = place[1] - '1';
	int dstCol = place[2] - 'a', dstRow = place[3] - '1';
	int i = 0;
	string newPlace = "";

	if (!(abs(dstCol - srcCol) == 1 && (abs(dstRow - srcRow) == 1 || abs(dstRow - srcRow) == 0)))
	{
		return INVALID_MOVE;
	}
	if (!(abs(dstCol - srcCol) == 0 && (abs(dstRow - srcRow) == 1 || abs(dstRow - srcRow) == 0)))
	{
		return INVALID_MOVE;
	}

	//
	newPlace += place[3] + place[4];
	setPlace(newPlace);
	b.MovePiece(place, getType());

	return VALID;
}