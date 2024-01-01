#include "Bishop.h"

Bishop::Bishop(const string place, const int color, const char type) : Piece(place, color, type) {}

Bishop::~Bishop() {}

int Bishop::move(const string place, Board* b)
{
	int srcCol = 0, srcRow = 0;
	int dstCol = 0, dstRow = 0;
	int i = 0, j = 0;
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

	if(abs(dstCol - srcCol) == abs(dstRow - srcRow))
	{
		if (srcRow > dstRow)
		{
			if (srcCol > dstCol)
			{
				for (i = 1; i < srcCol - dstCol; i++)
				{
					pl = (srcCol - i) + 'a';
					pl += (abs(srcRow - MAX_ROWS) + i) + '0';

					if (!b->CheckEmptyPlace(pl))
					{
						return INVALID_MOVE; //6
					}
				}
			}
			else
			{
				for (i = 1; i < dstCol - srcCol; i++)
				{
					pl = (srcCol + i) + 'a';
					pl += (abs(srcRow - MAX_ROWS) + i) + '0';

					if (!b->CheckEmptyPlace(pl))
					{
						return INVALID_MOVE; //6
					}
				}
			}
		}
		else
		{
			if (srcCol > dstCol)
			{
				for (i = 1; i < srcCol - dstCol; i++)
				{
					pl = (srcCol - i) + 'a';
					pl += (abs(srcRow - MAX_ROWS) - i) + '0';

					if (!b->CheckEmptyPlace(pl))
					{
						return INVALID_MOVE; //6
					}
				}
			}
			else
			{
				for (i = 1; i < dstCol - srcCol; i++)
				{
					pl = (srcCol + i) + 'a';
					pl += (abs(srcRow - MAX_ROWS) - i) + '0';

					if (!b->CheckEmptyPlace(pl))
					{
						return INVALID_MOVE; //6
					}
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

	////

	//if(b->isCheck() == this->getColor())
	//{
	//	//
	//	newPlace = place[2];
	//	newPlace += place[3];

	//	setPlace(newPlace);
	//	b->MovePiece(place);
	//}

	////

	return VALID;
}
