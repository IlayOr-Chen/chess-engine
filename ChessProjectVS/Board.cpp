#include "Board.h"
#include <iostream>
#include "King.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "Pawn.h"

using std::cout;
using std::endl;
using std::string;

//Constructor.
Board::Board()
{
	this->_currentTurn = 0;
	this->_lastCaptured = nullptr;
	
	//Initializing the board with null pointers.
	for (int i = 0; i < ROWS; i++)
	{
        for (int j = 0; j < COLS; j++) 
		{
                
            _board[i][j] = nullptr;
        }
    }

	SetBoard(START_BOARD);
}

// Destructor.
Board::~Board()
{
    // Delete each piece in array.
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (_board[i][j] != nullptr)
            {
                delete _board[i][j];
                _board[i][j] = nullptr;
            }
        }
    }
}

/*
This function sets the board by the give string.
input: a string that represents the board.
outut: none.
*/
void Board::SetBoard(const string board)
{
	int i = 0, j = 0, index = 0, currPieceColor = 0;
	string currPiecePlace;
	char currPieceType = ' ';

	// two loops that goes through all the places on Board:
	for (i = 0; i < ROWS; i++)
	{
		for (j = 0; j < COLS; j++)
		{
			// check if the current char is #, if so, clear the square on the board:
			if (board[index] == '#')
			{
				if (this->_board[i][j] != nullptr)
				{
					delete this->_board[i][j];
					this->_board[i][j] = nullptr;
				}
			}
			else
			{
				// if there is already a piece in the board, delete it (in case the function will be used for updating the board):
				if (this->_board[i][j] != nullptr)
				{
					delete this->_board[i][j];
				}

				// store the current piece place:
				currPiecePlace = j + 'a';
				currPiecePlace += abs(i - MAX_ROWS) + '0';

				// if the current letter is upper case letter, set the color to white, 
				// otherwise, set the color to black
				// and store the letter as the type of the current piece
				if(board[index] >= 'A' && board[index] <= 'Z')
				{
					currPieceColor = WHITE;
					currPieceType = board[index];
				}
				else
				{
					currPieceColor = BLACK;
					currPieceType = board[index];
				}

				// create a new piece according to the relevant type of piece in the current place on the board:
				switch (toupper(currPieceType))
				{
					case 'K':
						this->_board[i][j] = new King(currPiecePlace, currPieceColor, currPieceType);
						break;
					case 'R':
						this->_board[i][j] = new Rook(currPiecePlace, currPieceColor, currPieceType);
						break;
					case 'N':
						this->_board[i][j] = new Knight(currPiecePlace, currPieceColor, currPieceType);
						break;
					case 'B':
						this->_board[i][j] = new Bishop(currPiecePlace, currPieceColor, currPieceType);
						break;
					case 'Q':
						this->_board[i][j] = new Queen(currPiecePlace, currPieceColor, currPieceType);
						break;
					case 'P':
						this->_board[i][j] = new Pawn(currPiecePlace, currPieceColor, currPieceType);
						break;
				}
			}
			index++;
		}
	}
	// set the curretn turn as the given one:
	this->_currentTurn = board[index] - '0';
}

/*
This function returns a string that represents the board by the format.
input: none.
output: string board (in string).
*/
char* Board::getBoard() const
{
	int i = 0, j = 0, index = 0;
	char* brd = new char[STRING_SIZE];

	//Iterate over all the board and add it to the string.
	for(i = 0; i < ROWS; i++)
	{
		for(j = 0; j < COLS; j++)
		{
			//By the format, # represents empty square.
			if(this->_board[i][j] != nullptr)
			{
				brd[index] = this->_board[i][j]->getType();
			}
			else
			{
				brd[index] = '#';
			}
			index++;
		}
	}

	//Add current turn and \0 to the end the string & return it.
	brd[index++] = this->_currentTurn + '0';
	brd[index] = '\0';

	return brd;
}

//Getter function of _current - current move.
int Board::getCurrentColor() const
{
	return this->_currentTurn;
}

/*
This function check if the given square is empty or not.
input: string square.
output: true if empty, false else.
*/
bool Board::CheckEmptyPlace(const string place) const
{
	int co = 0, ro = 0;
	
	extract(ro, co, place);

	//Check if the specific square is empty and return true if it is.
	return (this->_board[ro][co] == nullptr);
}

/*
This function return the color in the given place.
input: string square.
output: color of the square.
*/
int Board::PlaceColor(const string place) const
{
	int co = 0, ro = 0;
	
	extract(ro, co, place);

	//Return the color if the square.
	return this->_board[ro][co]->getColor();
}

/*
This function extracts indexes from string.
input: reference to row, col and a string of place.
output: none.
*/
void Board::extract(int& row, int& col, const string place)
{
	//The indexes are passed through strings, we use these formulas to extract them.
	col = place[0] - 'a';
	row = abs(place[1] - '8');
}

/*
This function moves a piece on the board and saves any captured piece in _lastCaptured.
input: string place (2 chars of source and 2 char of destination).
output: none.
*/
void Board::MovePiece(const string place)
{
	int srcCol = 0, srcRow = 0;
	int dstCol = 0, dstRow = 0;

	// Extract the source and destination rows and cols from string.
	extract(srcRow, srcCol, place);
	extract(dstRow, dstCol, place.substr(2,2));

	// Save the destination piece instead of deleting it immediately (for rollback if needed).
	this->_lastCaptured = this->_board[dstRow][dstCol];

	// Move the source square to the destination square.
	this->_board[dstRow][dstCol] = this->_board[srcRow][srcCol];
	this->_board[srcRow][srcCol] = nullptr;
}

/*
This function reverts a move on the board and restores any captured piece.
input: place - original move string (source + destination), capturedPiece - piece that was on destination.
output: none.
*/
void Board::undoMove(const string place, Piece* capturedPiece)
{
	int srcCol = 0, srcRow = 0;
	int dstCol = 0, dstRow = 0;
	string srcPlace = place.substr(0, 2);

	// Extract the source and destination rows and cols from string.
	extract(srcRow, srcCol, srcPlace);
	extract(dstRow, dstCol, place.substr(2, 2));

	// Move the piece back to its source square and restore its saved place.
	this->_board[srcRow][srcCol] = this->_board[dstRow][dstCol];
	if (this->_board[srcRow][srcCol] != nullptr)
	{
		this->_board[srcRow][srcCol]->setPlace(srcPlace);
	}

	// Restore the captured piece to the destination square.
	this->_board[dstRow][dstCol] = capturedPiece;
}

/*
This function checks if the king of the given color is currently under check.
input: kingColor - WHITE or BLACK.
output: true if the king is in check, false otherwise.
*/
bool Board::isCheck(const int kingColor)
{
	int i = 0, j = 0;
	int savedTurn = this->_currentTurn;
	int opponentColor = (kingColor == WHITE) ? BLACK : WHITE;
	char targetKingType = (kingColor == WHITE) ? 'K' : 'k';
	bool kingFound = false;
	string kingPlace = "";
	string currPlace = "";
	string currToKing = "";
	Piece* cur = nullptr;

	// Find the target king on the board.
	for (i = 0; i < ROWS && !kingFound; i++)
	{
		for (j = 0; j < COLS; j++)
		{
			cur = this->_board[i][j];
			if (cur != nullptr && cur->getType() == targetKingType)
			{
				kingPlace = (char)(j + 'a');
				kingPlace += (char)(abs(i - MAX_ROWS) + '0');
				kingFound = true;
				break;
			}
		}
	}

	if (!kingFound)
	{
		return false;
	}

	// Check if any opponent piece can legally move to the king's square.
	for (i = 0; i < ROWS; i++)
	{
		for (j = 0; j < COLS; j++)
		{
			cur = this->_board[i][j];

			if (cur != nullptr && cur->getColor() == opponentColor)
			{
				currPlace = (char)(j + 'a');
				currPlace += (char)(abs(i - MAX_ROWS) + '0');
				currToKing = currPlace + kingPlace;

				this->_currentTurn = opponentColor;

				if (cur->move(currToKing, this) == VALID)
				{
					// Restore both the attacking piece and the king without allocating memory.
					Piece* capturedKing = this->_lastCaptured;
					this->_lastCaptured = nullptr;
					undoMove(currToKing, capturedKing);

					this->_currentTurn = savedTurn;
					return true;
				}
			}
		}
	}

	this->_currentTurn = savedTurn;
	return false;
}

/*
This function checks if the player of the given color is in checkmate.
input: color - WHITE or BLACK.
output: true if no legal move escapes check, false otherwise.
*/
bool Board::isCheckMate(const int color)
{
	int i = 0, j = 0, k = 0, l = 0;
	int savedTurn = this->_currentTurn;
	string srcPlace = "";
	string dstPlace = "";
	string moveStr = "";
	Piece* cur = nullptr;

	// Try every possible move for every piece of the given color.
	for (i = 0; i < ROWS; i++)
	{
		for (j = 0; j < COLS; j++)
		{
			cur = this->_board[i][j];

			if (cur != nullptr && cur->getColor() == color)
			{
				srcPlace = (char)(j + 'a');
				srcPlace += (char)(abs(i - MAX_ROWS) + '0');

				for (k = 0; k < ROWS; k++)
				{
					for (l = 0; l < COLS; l++)
					{
						dstPlace = (char)(l + 'a');
						dstPlace += (char)(abs(k - MAX_ROWS) + '0');
						moveStr = srcPlace + dstPlace;

						this->_currentTurn = color;

						if (cur->move(moveStr, this) == VALID)
						{
							// Save the captured piece and check if the king is still in check.
							Piece* captured = this->_lastCaptured;
							this->_lastCaptured = nullptr;

							bool stillInCheck = isCheck(color);

							// Revert the simulated move and restore the captured piece.
							undoMove(moveStr, captured);

							if (!stillInCheck)
							{
								this->_currentTurn = savedTurn;
								return false;
							}

							cur = this->_board[i][j];
						}
					}
				}
			}
		}
	}

	this->_currentTurn = savedTurn;
	return true;
}

/*
this function gets the place of two squares to move and return the move code of the move.
input: place - string with the source and destination squares of the move.
output: the code of the move to return to the frontend.
*/
int Board::handleMove(string place)
{
	int moveCode = 0;
	int srcCol = 0, srcRow = 0;

	moveCode = checkMoveInput(place);

	// Check if the given place is valid:
	if (moveCode != VALID)
	{
		return moveCode;
	}

	//Extract the source rows and cols of the squares from the place:
	extract(srcRow, srcCol, place);
	
	// Move the piece according to the given place:
	if (this->_board[srcRow][srcCol] != nullptr)
	{
		moveCode = this->_board[srcRow][srcCol]->move(place, this);
	}
	else
	{
		moveCode = WRONG_SOURCE;
	}

	// check if the move code is valid;
	if(moveCode < WRONG_SOURCE || moveCode > SAME_SOURCE_DESTINATION)
	{
		// Save the captured piece before calling isCheck so we can restore or delete it.
		Piece* capturedPiece = this->_lastCaptured;
		this->_lastCaptured = nullptr;

		// First check if the move leaves the current player's own king in check.
		if (isCheck(this->_currentTurn))
		{
			// Revert the move and restore the captured piece if there was one.
			undoMove(place, capturedPiece);
			return SELF_CHECK; // 4
		}

		// Move is finalized, so we can safely delete the captured piece.
		if (capturedPiece != nullptr)
		{
			delete capturedPiece;
		}

		int opponentColor = (this->_currentTurn == WHITE) ? BLACK : WHITE;

		// Check if the move caused check or checkmate on the opponent.
		if (isCheck(opponentColor))
		{
			if (isCheckMate(opponentColor))
			{
				moveCode = VALID_CHECKMATE; // 8
			}
			else
			{
				moveCode = VALID_CHECK; // 1
			}
		}

		// Swap the current turn.
		this->_currentTurn = opponentColor;
	}

	return moveCode;
}

/*
Function to print the board.
input: none.
ouptut: none.
*/
void Board::printBoard() const
{
	int i = 0, j = 0;

	//Iterate over the board and print it
	for (i = 0; i < ROWS; i++)
	{
		for (j = 0; j < COLS; j++)
		{
			//# represents empty
			if (this->_board[i][j] != nullptr)
			{
				cout << this->_board[i][j]->getType() << "  ";
			}
			else
			{
				cout << "#  ";
			}
		}
		cout << endl;
	}
}

/*
This function returns the code of the given command.
input: string command (2 chars of source and 2 char of destination).
output: codes:
				0 -	VALID					| if the command is okay							 | for example :  a2a3 , b3c5
				2 - WRONG_SOURCE			| if it's not the players turn that moves the piece  | for example :  a2a3 , d2d3 on black's move 
				3 - SAME_COLOR_DESTINATION  | if the source color and destination color are same | for example :  a1a2 , b2c2
				5 - INVALID_INDEXES         | if the user inputs invalid square				     | for example :  a0z3 , a1b
				7 - SAME_SOURCE_DESTINATION | if the source and destination are same			 | for example :  a1a1 , b4b4
*/
int Board::checkMoveInput(const string place)
{
	string srcSquare = "", destSquare = "";
	const int MIN_INX = 0, MAX_INX = 7, COMMAND_LENGTH = 4;
	int srcCol = 0, srcRow = 0;
	int dstCol = 0, dstRow = 0;

	//Command length must be 4.
	if(place.length() != COMMAND_LENGTH)
	{
		return INVALID_INDEXES; //5
	}

	//Add extract from the command the source and destination squares.
	srcSquare += place[0];
	srcSquare += place[1];

	destSquare += place[2];
	destSquare += place[3];

	//Extract the source and destination rows and cols from string.
	extract(srcRow, srcCol, place);
	extract(dstRow, dstCol, place.substr(2,2));
	
	//Check if the row and col are between 1 and 8.
	if(srcCol < MIN_INX || srcCol > MAX_INX || dstCol < MIN_INX || dstCol > MAX_INX || srcRow < MIN_INX || srcRow > MAX_INX || dstRow < MIN_INX || dstRow > MAX_INX)
	{
		return INVALID_INDEXES; //5
	}
	//Check if the source is equal to the destination.
	if(srcCol == dstCol && srcRow == dstRow)
	{
		return SAME_SOURCE_DESTINATION; //7
	}

	// Check if the source square is empty or doesn't have a piece of the current player:
	if (CheckEmptyPlace(srcSquare) || PlaceColor(srcSquare) != getCurrentColor())
	{
		return WRONG_SOURCE; //2
	}

	// check if the color of the destination square is equal to the current color player, that is, 
	// the destination square doesn't have a piece of the other player or the square is empty:
	if (!CheckEmptyPlace(destSquare))
	{
		if (PlaceColor(destSquare) == getCurrentColor())
		{
			return SAME_COLOR_DESTINATION; //3
		}
	}

	return VALID;
}