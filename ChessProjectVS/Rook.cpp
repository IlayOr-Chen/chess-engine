#include "Rook.h"

using std::string;

//Constructor
Rook::Rook(const string place, const int color, const char type) : Piece(place, color, type) {}

//Destructor
Rook::~Rook() {}

/*
This function moves the given source square to the given destination square (in the place string)
if it's a valid move (according to Rook's moves) and returns the code of the current move to return to the frontend.
input: place - string with the source and destination squares of the move.
	   b - a pointer to the board of the chess to move the given squares.
output: the code of the current move to return to the frontend
*/
int Rook::move(const string place, Board* b)
{
	int srcCol = 0, srcRow = 0;
	int dstCol = 0, dstRow = 0;
	int i = 0;
	string newPlace = "";
	string pl = "";

	//Check if the move is valid first.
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
	|ROOK'S MOVEMENT:                               |
	|-----------------------------------------------|
	|Only Vertically	    | a1a4 , h8h4           |
	|Only Horizontally		| a1e1 , h8d8           |
	|-----------------------------------------------|
	|Also we need to make sure that there aren't	|
	|pieces between the source and destination piece|
	|-----------------------------------------------|
	*/

	//Handle vertically movements.
	if (srcCol == dstCol && srcRow != dstRow)
	{
	    //Handle upwards vertically movement.
		if(srcRow > dstRow)
		{
			for (i = srcRow - 1; i > dstRow; i--)
			{
				//Save the current place.
				pl = "";
				pl += srcCol + 'a';
				pl += abs(i - '8');

				//If there is a piece between the rook and his
				//Destination than return invalid move code.
				if (!b->CheckEmptyPlace(pl))
				{
					return INVALID_MOVE; //6
				}
			}
		}
		//Handle downwards vertically movement.
		else
		{
			for (i = srcRow + 1; i < dstRow; i++)
			{
				//Save the current place.
				pl = "";
				pl += srcCol + 'a';
				pl += abs(i - '8');

				//If there is a piece between the rook and his
				//Destination than return invalid move code.
				if (!b->CheckEmptyPlace(pl))
				{
					return INVALID_MOVE; //6
				}
			}
		}
	}
	//Handle horizontally movements.
	else if(srcCol != dstCol && srcRow == dstRow)
	{
		//Handle left horizontally movement.
		if(srcCol > dstCol)
		{
			for (i = srcCol - 1; i > dstCol; i--)
			{
				//Save the current place.
				pl = "";
				pl += i + 'a';
				pl += abs(srcRow - MAX_ROWS) + '0';

				//If there is a piece between the rook and his
				//Destination than return invalid move code.
				if (!b->CheckEmptyPlace(pl))
				{
					return INVALID_MOVE; //6
				}
			}
		}
		//Handle right horizontally movement.
		else
		{
			for (i = srcCol + 1; i < dstCol; i++)
			{
				//Save the current place.
				pl = "";
				pl += i + 'a';
				pl += abs(srcRow - MAX_ROWS) + '0';

				//If there is a piece between the rook and his
				//Destination than return invalid move code.
				if (!b->CheckEmptyPlace(pl))
				{
					return INVALID_MOVE; //6
				}
			}
		}
	}
	//Handle general invalid move of the rook.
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