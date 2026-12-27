#include "Pawn.h"

using std::string;

//Constructor
Pawn::Pawn(const string place, const int color, const char type) : Piece(place, color, type) {}

//Destructor
Pawn::~Pawn() {}

/*
This function moves the given source square to the given destination square (in the place string)
if it's a valid move (according to Pawn's moves) and returns the code of the current move to return to the frontend.
input: place - string with the source and destination squares of the move.
	   b - a pointer to the board of the chess to move the given squares.
output: the code of the current move to return to the frontend
*/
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

	//Extract the source and destination rows and cols from string.
	Board::extract(srcRow, srcCol, place);
	Board::extract(dstRow, dstCol, place.substr(2, 2));

	/*
	|-------------------------------------------------------------|
	|PAWN'S MOVEMENT:                                             |
	|-------------------------------------------------------------|
	|Only Vertically (one step)					    | a2a3 , h7h6 |
	|Only Vertically (two steps) - (first move)	    | a2a4 , h7h5 |
	|Only Diagnoally (one step) - (eat)				| c2d3 , e7d6 |
	|-------------------------------------------------------------|
	|Also we need to make sure that there aren't	              |
	|pieces between the source and destination piece.             |
	|-------------------------------------------------------------|
	
	|----------------------------------------------------|
	|Colors Rules:										 |
	|----------------------------------------------------|
	|	WHITE											 |
	|			- starts from second row   (a2 - h2).	 |
	|			- move only upwards (row 2 -> row 8).    |
	|----------------------------------------------------|
	|	BLACK											 |
	|			- starts from seventh row   (a7 - h7).   |
	|			- move only downwards (row 7 -> row 1).  |
	|----------------------------------------------------|
	*/

	//Handle white movement
	if (this->getColor() == WHITE)
	{
		//Handle first move (2 steps) movement.
		if (abs(dstRow - srcRow) == TWO_SQUARES && srcCol == dstCol && srcRow == START_WHITE_ROW)
		{
			for (i = 1; i <= TWO_SQUARES; i++)
			{
				//Save the current place.
				pl = srcCol + 'a';
				pl += (abs(srcRow - MAX_ROWS) + i) + '0';

				//If there is a piece between the pawn and his
			    //Destination than return invalid move code.
				if (!b->CheckEmptyPlace(pl))
				{
					return INVALID_MOVE; //6
				}
			}
		}
		//Handle normal move (1 step) movement.
		else if (srcRow - dstRow == ONE_SQUARE && srcCol == dstCol)
		{
			//Save the current place.
			pl = dstCol + 'a';
			pl += (abs(dstRow - MAX_ROWS)) + '0';

			//If there is a piece between the pawn and his
			//Destination than return invalid move code.
			if (!b->CheckEmptyPlace(pl))
			{
				return INVALID_MOVE; //6
			}
		}
		//Handle eat movement for white
		else if (abs(dstCol - srcCol) == ONE_SQUARE && srcRow - dstRow == ONE_SQUARE) //eat
		{
			//Save the current place.
			pl = dstCol + 'a';
			pl += abs(dstRow - MAX_ROWS) + '0';

			//If there is a piece between the pawn and his
			//Destination than return invalid move code.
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
	//Handle black movement
	else if(this->getColor() == BLACK)
	{
		//Handle first move (2 steps) movement.
		if (abs(dstRow - srcRow) == TWO_SQUARES && srcCol == dstCol && srcRow == START_BLACK_ROW)
		{
			for (i = 1; i <= TWO_SQUARES; i++)
			{
				//Save the current place.
				pl = srcCol + 'a';
				pl += (abs(srcRow - MAX_ROWS) - i) + '0';

				//If there is a piece between the pawn and his
				//Destination than return invalid move code.
				if (!b->CheckEmptyPlace(pl))
				{
					return INVALID_MOVE; //6
				}
			}
		}
		//Handle normal move (1 step) movement.
		else if (dstRow - srcRow == ONE_SQUARE && srcCol == dstCol)
		{
			//Save the current place.
			pl = dstCol + 'a';
			pl += (abs(dstRow - MAX_ROWS)) + '0';

			//If there is a piece between the pawn and his
			//Destination than return invalid move code.
			if (!b->CheckEmptyPlace(pl))
			{
				return INVALID_MOVE; //6
			}
		}
		//Handle eat movement for black
		else if (abs(dstCol - srcCol) == ONE_SQUARE && dstRow - srcRow == ONE_SQUARE) //eat
		{
			//Save the current place.
			pl = dstCol + 'a';
			pl += abs(dstRow - MAX_ROWS) + '0';

			//If there is a piece between the pawn and his
			//Destination than return invalid move code.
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
	//Handle general invalid move of the pawn.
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
