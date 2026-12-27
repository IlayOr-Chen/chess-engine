#include "Queen.h"

using std::string;

//Constructor
Queen::Queen(const string place, const int color, const char type) : Piece(place, color, type) {}

//Destructor
Queen::~Queen() {}

/*
This function moves the given source square to the given destination square (in the place string)
if it's a valid move (according to Queen's moves) and returns the code of the current move to return to the frontend.
input: place - string with the source and destination squares of the move.
	   b - a pointer to the board of the chess to move the given squares.
output: the code of the current move to return to the frontend
*/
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

	//Extract the source and destination rows and cols from string.
	Board::extract(srcRow, srcCol, place);
	Board::extract(dstRow, dstCol, place.substr(2, 2));

	/*
	|-----------------------------------------------|
	|QUEEN'S MOVEMENT:                              |
	|-----------------------------------------------|
	|Only Vertically 	| d4d7 , d4d1               |
	|Only Horizontally  | d4c4 , d4e4               |
	|Only Diagnoally	| d4f6 , d4b6               |
	|-----------------------------------------------|
	|Also we need to make sure that there aren't	|
	|pieces between the source and destination piece|
	|-----------------------------------------------|
	*/

	//Handle diagnoally movements.
	if (abs(dstCol - srcCol) == abs(dstRow - srcRow))
	{
		//Handle upwards diagnoally movements.
		if (srcRow > dstRow)
		{
			//Handle left upwards diagnoally movements.
			if (srcCol > dstCol)
			{
				for (i = 1; i < srcCol - dstCol; i++)
				{
					//Save the current place.
					pl = (srcCol - i) + 'a';
					pl += (abs(srcRow - MAX_ROWS) + i) + '0';

					//If there is a piece between the bishop and his
					//Destination than return invalid move code.
					if (!b->CheckEmptyPlace(pl))
					{
						return INVALID_MOVE; //6
					}
				}
			}
			//Handle right upwards diagnoally movements.
			else
			{
				for (i = 1; i < dstCol - srcCol; i++)
				{
					//Save the current place.
					pl = (srcCol + i) + 'a';
					pl += (abs(srcRow - MAX_ROWS) + i) + '0';

					//If there is a piece between the bihsop and his
					//Destination than return invalid move code.
					if (!b->CheckEmptyPlace(pl))
					{
						return INVALID_MOVE; //6
					}
				}
			}
		}
		//Handle downwards diagnoally movements.
		else
		{
			//Handle left downwards diagnoally movements.
			if (srcCol > dstCol)
			{
				for (i = 1; i < srcCol - dstCol; i++)
				{
					//Save the current place.
					pl = (srcCol - i) + 'a';
					pl += (abs(srcRow - MAX_ROWS) - i) + '0';

					//If there is a piece between the bishop and his
					//Destination than return invalid move code.
					if (!b->CheckEmptyPlace(pl))
					{
						return INVALID_MOVE; //6
					}
				}
			}
			//Handle right downwards diagnoally movements.
			else
			{
				for (i = 1; i < dstCol - srcCol; i++)
				{
					//Save the current place.
					pl = (srcCol + i) + 'a';
					pl += (abs(srcRow - MAX_ROWS) - i) + '0';

					//If there is a piece between the bishop and his
					//Destination than return invalid move code.
					if (!b->CheckEmptyPlace(pl))
					{
						return INVALID_MOVE; //6
					}
				}
			}
		}
	}
	//Handle vertically movements.
	else if (srcCol == dstCol && srcRow != dstRow)
	{
		//Handle upwards verticall movements.
		if(srcRow > dstRow)
		{
			for (i = srcRow - 1; i > dstRow; i--)
			{
				//Save the current place.
				pl = "";
				pl += srcCol + 'a';
				pl += abs(i - '8');

				//If there is a piece between the queen and his
				//Destination than return invalid move code.
				if (!b->CheckEmptyPlace(pl))
				{
					return INVALID_MOVE; //6
				}
			}
		}
		//Handle downwards verticall movements.
		else
		{
			for (i = srcRow + 1; i < dstRow; i++)
			{
				//Save the current place.
				pl = "";
				pl += srcCol + 'a';
				pl += abs(i - '8');

				//If there is a piece between the queen and his
				//Destination than return invalid move code.
				if (!b->CheckEmptyPlace(pl))
				{
					return INVALID_MOVE; //6
				}
			}
		}
	}
	//Handle upwards horizontally movements.
	else if(srcCol != dstCol && srcRow == dstRow)
	{
		//Handle left upwards horizontally movements.
		if(srcCol > dstCol)
		{
			for (i = srcCol - 1; i > dstCol; i--)
			{
				//Save the current place.
				pl = "";
				pl += i + 'a';
				pl += abs(srcRow - MAX_ROWS) + '0';

				//If there is a piece between the queen and his
				//Destination than return invalid move code.
				if (!b->CheckEmptyPlace(pl))
				{
					return INVALID_MOVE; //6
				}
			}
		}
		//Handle right upwards horizontally movements.
		else
		{
			for (i = srcCol + 1; i < dstCol; i++)
			{
				//Save the current place.
				pl = "";
				pl += i + 'a';
				pl += abs(srcRow - MAX_ROWS) + '0';

				//If there is a piece between the queen and his
				//Destination than return invalid move code.
				if (!b->CheckEmptyPlace(pl))
				{
					return INVALID_MOVE; //6
				}
			}
		}
	}
	//Handle general invalid move of the queen.
	else
	{
		return INVALID_MOVE;
	}

	// Move the source square to the destination square and update the source place of the current piece:
	newPlace = place[2];
	newPlace += place[3];

	setPlace(newPlace);
	b->MovePiece(place);

	return VALID;
}
