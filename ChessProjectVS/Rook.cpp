#include "Rook.h"

Rook::Rook(const string place, const int color, const char type) : Piece(place, color, type)
{}

Rook::~Rook() {}

int Rook::move(const string place, Board* b)
{
	int srcCol = place[0] - 'a', srcRow = place[1] - '1';
	int dstCol = place[2] - 'a', dstRow = place[3] - '1';
	int i = 0;
	string newPlace = "";

	int moveInputCheck = Utils::checkMoveInput(place, *b);

	if (moveInputCheck != VALID)
	{
		return moveInputCheck;
	}

	srcCol = place[0] - 'a';
	srcRow = place[1] - '1';
	
	dstCol = place[2] - 'a';
	dstRow = place[3] - '1';

	if (srcCol == dstCol && srcRow != dstRow)
	{
		for (i = srcRow; i < dstRow; i++)
		{
			string pl = "";
			pl += srcCol + 'a';
			pl += i + '1';

			if (!b->CheckEmptyPlace(pl))
			{
				if (b->PlaceColor(pl) == getColor())
				{
					return INVALID_MOVE; //6
				}
			}
		}
	}
	else if(srcCol != dstCol && srcRow == srcRow)
	{
		for (i = srcCol; i < dstCol; i++)
		{
			string pl = "";
			pl += i + 'a';
			pl += srcRow + '1';

			if(!b->CheckEmptyPlace(pl))
			{
				if(b->PlaceColor(pl) == getColor())
				{
					return INVALID_MOVE; //6
				}
			}
		}
	}

	//
	newPlace += place[3] + place[4];
	setPlace(newPlace);
	b->MovePiece(place, getType());

	return VALID;
}