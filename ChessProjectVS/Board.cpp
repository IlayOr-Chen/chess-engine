#include "Board.h"
#include <iostream>

Board::Board()
{
	this->_current = 0;
	SetBoard(START_BOARD);
}

Board::~Board(){}

char* Board::getBoard() const
{
	int i = 0, j = 0, index = 0;
	char* brd = new char[ROWS + COLS + 2];

	for(i = 0; i < ROWS; i++)
	{
		for(j = 0; j < COLS; j++)
		{
			brd[index++] = this->_board[i][j];
		}
	}
	brd[index++] = this->_current;
	brd[index] = '\0';
}

int Board::getCurrentColor() const
{
	return this->_current;
}

bool Board::CheckPlace(const string place) const
{
	int ro = place[0] - 'a';
	int co = place[1] - '1';

	return this->_board[ro][co] != '#';
}

int Board::PlaceColor(const string place) const
{
	if(!CheckPlace(place))
	{
		return NONE;
	}
	int ro = place[0] - 'a';
	int co = place[1] - '1';
	char piece = this->_board[ro][co];

	if(piece >= 'a' && piece <= 'z')
	{
		return BLACK;
	}
	return WHITE; 
}

void Board::SetBoard(const string board)
{
	int i = 0, j = 0, index = 0;
	for(i = 0; i < ROWS; i++)
	{
		for(j = 0; j < COLS; j++)
		{
			this->_board[i][j] = board[index++];
		}
	}
	this->_current = board[index];
}

void Board::MovePiece(const string place, const char pieceType)
{
	int srcCol = place[0] - 'a', srcRow = place[1] - '1';
	int dstCol = place[2] - 'a', dstRow = place[3] - '1';
	
	this->_board[srcRow][srcCol] = '#';
	this->_board[dstRow][dstCol] = pieceType;
}

int Board::inBounds(const string place)
{
	if(place.length() != 4)
	{
		return INVALID_INDEXES;
	}
	int srcCol = place[0] - 'a', srcRow = place[1] - '1';
	int dstCol = place[2] - 'a', dstRow = place[3] - '1';

	if(srcCol < 1 || srcCol > 8 || dstCol < 1 || dstCol > 8 || srcRow < 1 || srcRow > 8 || dstRow < 1 || dstRow > 8)
	{
		return INVALID_INDEXES;
	}
	if(srcCol == dstCol && srcRow == dstRow)
	{
		return SAME_SOURCE_DESTINATION;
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
			cout << this->_board[i][j] << "  ";
		}

		cout << endl;
	}
}

int Board::isCheck() const
{
	return 0;
}
