#include "King.h"

using std::string;

//Constructor
King::King(const string place, const int color, const char type) : Piece(place, color, type) {}

//Destructor
King::~King() {}


/*
This function moves the given source square to the given destination square (in the place string)
if it's a valid move (according to King's moves) and returns the code of the current move to return to the frontend.
input: place - string with the source and destination squares of the move.
	   b - a pointer to the board of the chess to move the given squares.
output: the code of the current move to return to the frontend
*/
int King::move(const string place, Board* b)
{
	const int ONE_SQUARE = 1;
	int srcCol = 0, srcRow = 0;
	int dstCol = 0, dstRow = 0;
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
	|-----------------------------------------------|
	|KING'S MOVEMENT:                               |
	|-----------------------------------------------|
	|Only diagnoally   (one step) | d4e5 , d4c3     |
	|Only vertically   (one step) | d4d5 , d4d3     |
	|Only horizontally (one step) | d4e4 , d4c4		|
	|-----------------------------------------------|
	*/

	//Handle a movement that is not simillar to the one written before.
	if (!((abs(dstCol - srcCol) == ONE_SQUARE || (abs(dstCol - srcCol) == 0)) && (abs(dstRow - srcRow) == ONE_SQUARE || abs(dstRow - srcRow) == 0)))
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