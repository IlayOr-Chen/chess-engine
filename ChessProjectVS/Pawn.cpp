#include "Pawn.h"

Pawn::Pawn(const string place, const int color, const char type) : Piece(place, color, type) {}

Pawn::~Pawn() {}

int Pawn::move(const string place, Board* b)
{
	const int TWO_SQUARES = 2, ONE_SQUARE = 1;
	const int START_BLACK_ROW = 1, START_WHITE_ROW = 6;
	int srcCol = 0, srcRow = 0;
	int dstCol = 0, dstRow = 0;
	int i = 0, j = 0, k = 0;
	string pl = "", newPlace = "";

	int moveInputCheck = b->checkMoveInput(place);
	
	if (moveInputCheck != VALID)
	{
		return moveInputCheck;
	}

	srcCol = place[0] - 'a';
	srcRow = abs(place[1] - '8');

	dstCol = place[2] - 'a';
	dstRow = abs(place[3] - '8');

	
	if (this->getColor() == WHITE)
	{
		if (abs(dstRow - srcRow) == TWO_SQUARES && srcCol == dstCol && srcRow == START_WHITE_ROW)
		{
			for (i = 1; i <= TWO_SQUARES; i++)
			{
				pl = srcCol + 'a';
				pl += (abs(srcRow - MAX_ROWS) + i) + '0';

				if (!b->CheckEmptyPlace(pl))
				{
					return INVALID_MOVE; //6
				}
			}
		}
		else if (srcRow - dstRow == ONE_SQUARE && srcCol == dstCol)
		{
			pl = dstCol + 'a';
			pl += (abs(dstRow - MAX_ROWS)) + '0';

			if (!b->CheckEmptyPlace(pl))
			{
				return INVALID_MOVE; //6
			}
		}
		else if (abs(dstCol - srcCol) == ONE_SQUARE && srcRow - dstRow == ONE_SQUARE) //eat
		{
			pl = dstCol + 'a';
			pl += abs(dstRow - MAX_ROWS) + '0';

			if (b->CheckEmptyPlace(pl))
			{
				return INVALID_MOVE; //6
			}
		}
		else
		{
			return INVALID_MOVE;
		}
	}
	else if(this->getColor() == BLACK)
	{
		if (abs(dstRow - srcRow) == TWO_SQUARES && srcCol == dstCol && srcRow == START_BLACK_ROW)
		{
			for (i = 1; i <= TWO_SQUARES; i++)
			{
				pl = srcCol + 'a';
				pl += (abs(srcRow - MAX_ROWS) - i) + '0';

				if (!b->CheckEmptyPlace(pl))
				{
					return INVALID_MOVE; //6
				}
			}
		}
		else if (dstRow - srcRow == ONE_SQUARE && srcCol == dstCol)
		{
			pl = dstCol + 'a';
			pl += (abs(dstRow - MAX_ROWS)) + '0';

			if (!b->CheckEmptyPlace(pl))
			{
				return INVALID_MOVE; //6
			}
		}
		else if (abs(dstCol - srcCol) == ONE_SQUARE && dstRow - srcRow == ONE_SQUARE) //eat
		{
			pl = dstCol + 'a';
			pl += abs(dstRow - MAX_ROWS) + '0';

			if (b->CheckEmptyPlace(pl))
			{
				return INVALID_MOVE; //6
			}
		}
		else
		{
			return INVALID_MOVE;
		}
	}
	else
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
