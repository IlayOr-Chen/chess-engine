#include "Bishop.h"

Bishop::Bishop(const string place, const int color, const char type) : Piece(place, color, type) {}

Bishop::~Bishop() {}

int Bishop::move(const string place, Board* b)
{
	int srcCol = 0, srcRow = 0;
	int dstCol = 0, dstRow = 0;
	int i = 0;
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

	if((abs(dstCol - srcCol) == 0))
	{
		return INVALID_MOVE;
	}

	//
	newPlace += place[3] + place[4];
	setPlace(newPlace);
	b->MovePiece(place);

	return VALID;
}
