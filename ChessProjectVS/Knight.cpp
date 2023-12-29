#include "Knight.h"

Knight::Knight(const string place, const int color, const char type) : Piece(place, color, type) {}

Knight::~Knight() {}

int Knight::move(const string place, Board* b)
{
	const int ONE_SQUARE = 1, TWO_SQUARES = 2;
	int srcCol = place[0] - 'a', srcRow = place[1] - '1';
	int dstCol = place[2] - 'a', dstRow = place[3] - '1';
	int i = 0;
	string newPlace = "";

	int moveInputCheck = b->checkMoveInput(place);

	if (moveInputCheck != VALID)
	{
		return moveInputCheck;
	}

	srcCol = place[0] - 'a';
	srcRow = place[1] - '1';

	dstCol = place[2] - 'a';
	dstRow = place[3] - '1';

	if ((abs(dstCol - srcCol) == ONE_SQUARE && abs(dstRow - srcRow) == TWO_SQUARES) || (abs(dstCol - srcCol) == TWO_SQUARES && abs(dstRow - srcRow) == ONE_SQUARE))
	{
		//
		newPlace += place[3] + place[4];
		setPlace(newPlace);
		b->MovePiece(place, getType());

		return VALID;
	}
	else
	{
		return INVALID_MOVE; //6
	}
}
