#include "Utils.h"

int Utils::checkMove(const Piece* p, const string place, const Board b) 
{
	char ch = p->getType();
	int srcCol = place[0] - 'a', srcRow = place[1] - '1';
	int dstCol = place[2] - 'a', dstRow = place[3] - '1';
	int i = 0;
	int ret = checkMoveInput(place, b);

	if(ret != VALID)
	{
		return ret;
	}

	switch (ch)
	{
	case ('K'):
		if(abs(dstCol - srcCol) == 1 && (abs(dstRow - srcRow) == 1 || abs(dstRow - srcRow) == 0))
		{
			return VALID;
		}
		if(abs(dstCol - srcCol) == 0 && (abs(dstRow - srcRow) == 1 || abs(dstRow - srcRow) == 0))
		{
			return VALID;
		}
		return INVALID_MOVE;
		break;

	case ('R'):
		if(srcCol == dstCol && srcRow != dstRow)
		{
			for (i = srcRow; i < dstRow; i++)
			{
				string pl = "";
				pl += srcCol + 'a';
				pl += i + '1';

				if (!b.CheckEmptyPlace(pl))
				{
					if (b.PlaceColor(pl) == p->getColor())
					{
						return INVALID_MOVE;
					}
				}
			}

			return VALID;
		}
		if(srcCol != dstCol && srcRow == srcRow)
		{
			for (i = srcCol; i < dstCol; i++)
			{
				string pl = "";
				pl += i + 'a';
				pl += srcRow + '1';

				if(!b.CheckEmptyPlace(pl))
				{
					if(b.PlaceColor(pl) == p->getColor())
					{
						return INVALID_MOVE;
					}
				}
			}
			return VALID;
		}
		return INVALID_MOVE;
		break;
	
	case ('N'):
		if(abs(dstCol - srcCol) == 1 && abs(dstRow - srcRow) == 2)
		{
			return VALID;
		}
		if(abs(dstCol - srcCol) == 2 && abs(dstRow - srcRow) == 1)
		{
			return VALID;
		}
		return INVALID_MOVE;
		break;

	default:
		return VALID;
		break;
	}
}

int Utils::checkMoveInput(const string place, const Board b) 
{
	string srcSquare = "", destSquare = "";

	int inBoundsCode = Board::inBounds(place);
	if (inBoundsCode != VALID)
	{
		return inBoundsCode;
	}

	srcSquare = place[0] + place[1];
	destSquare = place[2] + place[3];

	// check if the color of the source square isn't equal to the current color player, that is, 
	// the source square doesn't have a piece of the current player:
	if (!b.CheckEmptyPlace(srcSquare) && b.PlaceColor(srcSquare) != b.getCurrentColor())
	{
		return WRONG_SOURCE; //2
	}

	// check if the color of the destination square is equal to the current color player, that is, 
	// the destination square doesn't have a piece of the other player or the square is empty:
	if (!b.CheckEmptyPlace(destSquare) && b.PlaceColor(destSquare) == b.getCurrentColor())
	{
		return SAME_COLOR_DESTINATION; //3
	}

	// check if the source square is equal to the destination square:
	if (srcSquare == destSquare)
	{
		return SAME_SOURCE_DESTINATION; //7
	}

	return VALID;
}