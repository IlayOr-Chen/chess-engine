#include "Queen.h"

Queen::Queen(const string place, const int color, const char type) : Piece(place, color, type) {}

Queen::~Queen() {}

int Queen::move(const string place, Board* b)
{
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

	if (abs(dstCol - srcCol) == abs(dstRow - srcRow))
	{
		if (srcRow > dstRow)
		{
			for (i = 1; i < abs(dstCol - srcCol); i++)
			{
				pl = (srcCol + i) + 'a';
				pl += (abs(srcRow - MAX_ROWS) + i) + '0';

				if (!b->CheckEmptyPlace(pl))
				{
					return INVALID_MOVE; //6
				}
			}
		}
		else
		{
			for (i = 1; i < abs(dstCol - srcCol); i++)
			{
				pl = (srcCol - i) + 'a';
				pl += (abs(srcRow - MAX_ROWS) - i) + '0';

				if (!b->CheckEmptyPlace(pl))
				{
					return INVALID_MOVE; //6
				}
			}
		}
	}
	else if (srcCol == dstCol && srcRow != dstRow)
	{
		if(srcRow > dstRow)
		{
			for (i = srcRow - 1; i > dstRow; i--)
			{
				pl = "";
				pl += srcCol + 'a';
				pl += abs(i - '8');

				if (!b->CheckEmptyPlace(pl))
				{
					return INVALID_MOVE; //6
				}
			}
		}
		else
		{
			for (i = srcRow + 1; i < dstRow; i++)
			{
				pl = "";
				pl += srcCol + 'a';
				pl += abs(i - '8');

				if (!b->CheckEmptyPlace(pl))
				{
					return INVALID_MOVE; //6
				}
			}
		}
	}
	else if(srcCol != dstCol && srcRow == dstRow)
	{
		if(srcCol > dstCol)
		{
			for (i = srcCol - 1; i > dstCol; i--)
			{
				pl = "";
				pl += i + 'a';
				pl += srcRow + '0';

				if (!b->CheckEmptyPlace(pl))
				{
					return INVALID_MOVE; //6
				}
			}
		}
		else
		{
			for (i = srcCol + 1; i < dstCol; i++)
			{
				pl = "";
				pl += i + 'a';
				pl += srcRow + '0';

				if (!b->CheckEmptyPlace(pl))
				{
					return INVALID_MOVE; //6
				}
			}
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
