#include "Board.h"
#include <iostream>
#include "King.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "Pawn.h"

Board::Board()
{
	this->_currentTurn = 0;
	
	//Initializing the board
	for (int i = 0; i < ROWS; ++i) {
            for (int j = 0; j < COLS; ++j) {
                
                _board[i][j] = nullptr;
            }
    }

	SetBoard(START_BOARD);
}

Board::~Board(){}

void Board::SetBoard(const string board)
{
	const int LOWER_TO_CAPITAL = 32;
	int i = 0, j = 0, index = 0, currPieceColor = 0;
	string currPiecePlace;
	char currPieceType = ' ';

	for (i = 0; i < ROWS; i++)
	{
		for (j = 0; j < COLS; j++)
		{
			if (board[index] != '#')
			{
				if (this->_board[i][j] != nullptr)
				{
					delete this->_board[i][j];
				}

				currPiecePlace = i + 'a';
				currPiecePlace += j + '1';

				if(board[index] >= 'A' && board[index] <= 'Z')
				{
					currPieceColor = WHITE;
					currPieceType = board[index];
				}
				else
				{
					currPieceColor = BLACK;
					currPieceType = board[index] - LOWER_TO_CAPITAL;
				}

				switch (currPieceType)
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
	this->_currentTurn = board[index] - '0';
}

char* Board::getBoard() const
{
	int i = 0, j = 0, index = 0;
	const int CAPITAL_TO_LOWER = 32;
	char* brd = new char[STRING_SIZE];

	for(i = 0; i < ROWS; i++)
	{
		for(j = 0; j < COLS; j++)
		{
			if(this->_board[i][j] != nullptr)
			{
				if (this->_board[i][j]->getColor() == BLACK)
				{
					brd[index] = this->_board[i][j]->getType() + CAPITAL_TO_LOWER;
				}
				else
				{
					brd[index] = this->_board[i][j]->getType();
				}
			}
			else
			{
				brd[index] = '#';
			}

			index++;
		}
	}

	brd[index++] = this->_currentTurn - '0';
	brd[index] = '\0';

	return brd;
}

int Board::getCurrentColor() const
{
	return this->_currentTurn;
}

bool Board::CheckEmptyPlace(const string place) const
{
	int ro = place[0] - 'a';
	int co = place[1] - '1';

	return this->_board[ro][co] == nullptr;
}

int Board::PlaceColor(const string place) const
{
	int ro = place[0] - 'a';
	int co = place[1] - '1';

	if (CheckEmptyPlace(place))
	{
		return NONE; //-1
	}

	return this->_board[ro][co]->getColor();
}

void Board::MovePiece(const string place, const char pieceType)
{
	int srcCol = place[0] - 'a', srcRow = place[1] - '1';
	int dstCol = place[2] - 'a', dstRow = place[3] - '1';
	string new_place = "";

	new_place = place[2] + place[3];

	if(this->_board[dstRow][dstCol] != nullptr)
	{
		delete this->_board[dstRow][dstCol];
	}

	this->_board[dstRow][dstCol] = this->_board[srcRow][srcCol];
	this->_board[srcRow][srcCol] = nullptr;
}

int Board::inBounds(const string place)
{
	const int MIN_COL = 1, MIN_ROW = 1;

	if(place.length() != 4)
	{
		return INVALID_INDEXES; //5
	}

	int srcCol = place[0] - 'a', srcRow = place[1] - '1';
	int dstCol = place[2] - 'a', dstRow = place[3] - '1';

	if(srcCol < MIN_COL || srcCol > COLS || dstCol < MIN_COL || dstCol > COLS || srcRow < MIN_ROW || srcRow > ROWS || dstRow < MIN_ROW || dstRow > ROWS)
	{
		return INVALID_INDEXES; //5
	}
	if(srcCol == dstCol && srcRow == dstRow)
	{
		return SAME_SOURCE_DESTINATION; //7
	}

	return VALID;
}

void Board::printBoard() const
{
	int i = 0, j = 0;

	for(i = 0; i < ROWS; i++)
	{
		for(j = 0; j < COLS; j++)
		{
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

int Board::isCheck() const
{
	//int white_king_row = 0, white_king_col = 0;
	//int black_king_row = 0, black_king_col = 0;
	//bool white_found = false, black_found = false;
	//int i = 0, j = 0;
	//char cur = ' ';

	////Find both kings indexes
	//for(i = 0; i < ROWS; i++)
	//{
	//	for(j = 0; j < COLS; j++)
	//	{
	//		cur = this->_board[i][j];
	//		if(cur == 'K')
	//		{
	//			white_king_row = i;
	//			white_king_col = j;
	//			white_found = true;
	//		}
	//		if(cur == 'k')
	//		{
	//			black_king_row = i;
	//			black_king_col = j;
	//			black_found = true;
	//		}
	//		if(white_found && black_found)
	//		{
	//			break;
	//		}
	//	}
	//}

	////White king check
	//for(i = 0; i < ROWS; i++)
	//{
	//	for(j = 0; j < COLS; j++)
	//	{
	//		cur = this->_board[i][j];
	//		if(cur >= 'a' && cur < 'z')
	//		{
	//			
	//		}
	//	}
	//}


	return 0;
}


int Board::handleMove(string place)
{
	int moveCode = 0;
	int srcCol = 0, srcRow = 0;

	int inBoundsCode = inBounds(place);
	//
	if (inBoundsCode != VALID) 
	{
		return inBoundsCode;
	}

	srcCol = place[0] - 'a';
	srcRow = place[1] - '1';
	
	if (this->_board[srcRow][srcCol] != nullptr)
	{
		this->_board[srcRow][srcCol]->move(place, this);
	}
	else
	{
		moveCode = WRONG_SOURCE; //2
	}

	return moveCode;
}

int Board::checkMoveInput(const string place)
{
	string srcSquare = "", destSquare = "";

	int inBoundsCode = inBounds(place);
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