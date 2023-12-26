#include "Rook.h"

Rook::Rook(const string place, const int color, const char type) : Piece(place, color, type), _onThreat(false), _hasMoved(false) 
{}

Rook::~Rook() {}

void Rook::castle() {}

int Rook::move(const string place, Board& b)
{
	int ret = Utils::checkMoveInput(place, b);
	int srcCol = place[0] - 'a', srcRow = place[1] - '1';
	int dstCol = place[2] - 'a', dstRow = place[3] - '1';
	int i = 0;
	string newPlace = "";

	if (srcCol == dstCol && srcRow != dstRow)
	{
		for (i = srcRow; i < dstRow; i++)
		{
			string pl = "";
			pl += srcCol + 'a';
			pl += i + '1';

			if (b.CheckPlace(pl))
			{
				if (b.PlaceColor(pl) == getColor())
				{
					return INVALID_MOVE;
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

			if(b.CheckPlace(pl))
			{
				if(b.PlaceColor(pl) == getColor())
				{
					return INVALID_MOVE;
				}
			}
		}
	}

	//
	newPlace += place[3] + place[4];
	setPlace(newPlace);
	b.MovePiece(place, getType());

	return VALID;
}