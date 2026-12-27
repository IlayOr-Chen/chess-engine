#include "Knight.h"

using std::string;

//Constructor
Knight::Knight(const string place, const int color, const char type) : Piece(place, color, type) {}

//Destructor
Knight::~Knight() {}

/*
This function moves the given source square to the given destination square (in the place string)
if it's a valid move (according to King's moves) and returns the code of the current move to return to the frontend.
input: place - string with the source and destination squares of the move.
	   b - a pointer to the board of the chess to move the given squares.
output: the code of the current move to return to the frontend
*/
int Knight::move(const string place, Board* b)
{
	const int ONE_SQUARE = 1, TWO_SQUARES = 2;
	int srcCol = 0, srcRow = 0;
	int dstCol = 0, dstRow = 0;
	int i = 0;
	string newPlace = "";

	int moveInputCheck = b->checkMoveInput(place);

	if (moveInputCheck != VALID)
	{
		return moveInputCheck;
	}

	//Extract the source and destination rows and cols from string.
	Board::extract(srcRow, srcCol, place);
	Board::extract(dstRow, dstCol, place.substr(2, 2));

	/*
	|-------------------------------------------------------------------------------|
	|KNIGHT'S MOVEMENT:																|
	|-------------------------------------------------------------------------------|
	|Two squares vertically and one square horizontally	    | d4c6 , d4e6           |
	|Two squares horizontally and one square vertically	    | d4b3 , d4f3           |
	|-------------------------------------------------------------------------------|
	*/

	//Handle a movement that is simillar to the one written before.
	if ((abs(dstCol - srcCol) == ONE_SQUARE && abs(dstRow - srcRow) == TWO_SQUARES) || (abs(dstCol - srcCol) == TWO_SQUARES && abs(dstRow - srcRow) == ONE_SQUARE))
	{
		// Move the source square to the destination square and update the source place of the current piece:
		newPlace = place[2];
		newPlace += place[3];

		setPlace(newPlace);
		b->MovePiece(place);

		return VALID;
	}
	//Handle general invalid move of the knight.
	else
	{
		return INVALID_MOVE; //6
	}
}
