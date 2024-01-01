#include "King.h"

King::King(const string place, const int color, const char type) : Piece(place, color, type) {}

King::~King() {}

int King::move(const string place, Board* b)
{
	const int ONE_SQUARE = 1;
	int srcCol = 0, srcRow = 0;
	int dstCol = 0, dstRow = 0;
	string newPlace = "";

	int moveInputCheck = b->checkMoveInput(place);

	if (moveInputCheck != VALID)
	{
		return moveInputCheck;
	}

	srcCol = place[0] - 'a';
	srcRow = abs(place[1] - '8');

	dstCol = place[2] - 'a';
	dstRow = abs(place[3] - '8');

	if (!((abs(dstCol - srcCol) == ONE_SQUARE || (abs(dstCol - srcCol) == 0)) && (abs(dstRow - srcRow) == ONE_SQUARE || abs(dstRow - srcRow) == 0)))
	{
		return INVALID_MOVE;
	}

	//
	newPlace = place[2];
	newPlace += place[3];

	setPlace(newPlace);
	b->MovePiece(place);

	return VALID;
}