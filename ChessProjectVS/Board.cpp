#include "Board.h"
#include <iostream>
#include "King.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "Pawn.h"

//Constructor
Board::Board()
{
	this->_currentTurn = 0;
	
	//Initializing the board with null pointers
	for (int i = 0; i < ROWS; ++i)
	{
        for (int j = 0; j < COLS; ++j) 
		{
                
            _board[i][j] = nullptr;
        }
    }

	SetBoard(START_BOARD);
}

//Destructor
Board::~Board()
{
	//Delete each piece in array & delete the array
	for (int i = 0; i < ROWS; ++i)
	{
        for (int j = 0; j < COLS; ++j) 
		{
            if(_board[i][j] != nullptr)
			{
				delete _board[i][j];
			}
            
        }
    }
	delete [] _board;
}

void Board::SetBoard(const string board)
{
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

				currPiecePlace = j + 'a';
				currPiecePlace += abs(i - MAX_ROWS) + '0';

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
	this->_currentTurn = board[index] - '0';
}

/*
This function returns a string that represents the board by the format.
input: none.
output: the board (in string).
*/
char* Board::getBoard() const
{
	int i = 0, j = 0, index = 0;
	const int CAPITAL_TO_LOWER = 32;
	char* brd = new char[STRING_SIZE];

	//Iterate over
	for(i = 0; i < ROWS; i++)
	{
		for(j = 0; j < COLS; j++)
		{
			if(this->_board[i][j] != nullptr)
			{
				if (this->_board[i][j]->getColor() == BLACK)
				{
					brd[index] = this->_board[i][j]->getType();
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

	brd[index++] = this->_currentTurn + '0';
	brd[index] = '\0';

	return brd;
}

int Board::getCurrentColor() const
{
	return this->_currentTurn;
}

bool Board::CheckEmptyPlace(const string place) const
{
	int co = place[0] - 'a';
	int ro = abs(place[1] - '8');

	return (this->_board[ro][co] == nullptr);
}

int Board::PlaceColor(const string place) const
{
	int co = place[0] - 'a';
	int ro = abs(place[1] - '8');

	if (CheckEmptyPlace(place))
	{
		return NONE; //-1
	}

	return this->_board[ro][co]->getColor();
}

void Board::MovePiece(const string place)
{
	int srcCol = place[0] - 'a', srcRow = abs(place[1] - '8');
	int dstCol = place[2] - 'a', dstRow = abs(place[3] - '8');

	if(this->_board[dstRow][dstCol] != nullptr)
	{
		delete this->_board[dstRow][dstCol];
	}

	this->_board[dstRow][dstCol] = this->_board[srcRow][srcCol];
	this->_board[srcRow][srcCol] = nullptr;
}

int Board::inBounds(const string place)
{
	const int MIN_INX = 0, MAX_INX = 7;

	if(place.length() != 4)
	{
		return INVALID_INDEXES; //5
	}

	int srcCol = place[0] - 'a', srcRow = abs(place[1] - '8');
	int dstCol = place[2] - 'a', dstRow = abs(place[3] - '8');

	if(srcCol < MIN_INX || srcCol > MAX_INX || dstCol < MIN_INX || dstCol > MAX_INX || srcRow < MIN_INX || srcRow > MAX_INX || dstRow < MIN_INX || dstRow > MAX_INX)
	{
		return INVALID_INDEXES; //5
	}
	if(srcCol == dstCol && srcRow == dstRow)
	{
		return SAME_SOURCE_DESTINATION; //7
	}

	return VALID;
}

int Board::isCheck()
{
	int white_king_row, white_king_col;
	int black_king_row, black_king_col;
	int currTurn = this->_currentTurn;
	int i = 0, j = 0, k = 0, l = 0;
	bool check_white = false, check_black = false;
	char currRow, currCol;
	char currColPiece, currRowPiece;
	bool white_found = false, black_found = false;
	
	string white_king_pl, black_king_pl;
	string currPlace;
	string currToKing, kingToCurr;
	Piece* cur;
	Piece* Black_King = nullptr;
	Piece* White_King = nullptr;
	string currPlacePiece;

	//Find both kings indexes
	for(i = 0; i < ROWS; i++)
	{
		for(j = 0; j < COLS; j++)
		{
			cur = this->_board[i][j];

			if(cur != nullptr)
			{
				if(cur->getType() == 'k')
				{
					Black_King = new King(cur->getPlace(), cur->getColor(), cur->getType());

					black_king_col = j;
					black_king_row = i;

					black_king_pl = black_king_col + 'a';
					black_king_pl += abs(black_king_row - MAX_ROWS) + '0';

					black_found = true;
				}
				else if(cur->getType() == 'K')
				{
					White_King = new King(cur->getPlace(), cur->getColor(), cur->getType());

					white_king_col = j;
					white_king_row = i;

					white_king_pl = white_king_col + 'a';
					white_king_pl += abs(white_king_row - MAX_ROWS) + '0';

					white_found = true;
				}
			}
		}
		if (white_found && black_found)
		{
			break;
		}
	}

	//Check for both kings
	for(i = 0; i < ROWS; i++)
	{
		for(j = 0; j < COLS; j++)
		{
			cur = this->_board[i][j];

			if(cur != nullptr)
			{
				currCol = j + 'a';
				currRow = abs(i - MAX_ROWS) + '0';
				currPlace = currCol;
				currPlace += currRow;

				if (cur->getType() >= 'a' && cur->getType() <= 'z')//Add function canGo()
				{
					currToKing = currPlace;
					currToKing += white_king_pl;
					this->_currentTurn = BLACK;
					if(cur->move(currToKing, this) == VALID)
					{
						kingToCurr = white_king_pl;
						kingToCurr += currPlace;

						MovePiece(kingToCurr);
						cur->setPlace(currPlace);

						this->_board[white_king_row][white_king_col] = White_King;
						
						this->_currentTurn = currTurn;
						return WHITE_KING_CHECK;
					}
				}
				else if(cur->getType() >= 'A' && cur->getType() <= 'Z')
				{
					currToKing = currPlace;
					currToKing += black_king_pl;
					this->_currentTurn = WHITE;
					if (cur->move(currToKing, this) == VALID)
					{
						kingToCurr = black_king_pl;
						kingToCurr += currPlace;

						MovePiece(kingToCurr);
						cur->setPlace(currPlace);

						this->_board[black_king_row][black_king_col] = Black_King;

						this->_currentTurn = currTurn;
						return BLACK_KING_CHECK;
					}
				}
			}
		}
	}
	this->_currentTurn = currTurn;

	return NO_CHECK;
}

bool Board::isCheckMate(const int color)
{
	int i = 0, j = 0, k = 0, l = 0;
	char currColPiece, currRowPiece;
	char currRow, currCol;
	bool checkCheckMate = true;
	int currTurn = this->_currentTurn;
	char currPieceType = ' ';
	string currPlacePiece;
	string currPlace;
	string currToKing, kingToCurr;
	string currToPlace;
	string PlaceToCurr;
	Piece* cur;
	Piece* curPiece = nullptr;
	Piece* dstPiece = nullptr;

	for (i = 0; i < ROWS; i++)
	{
		for (j = 0; j < COLS; j++)
		{
			cur = this->_board[i][j];

			if (cur != nullptr)
			{
				currCol = j + 'a';
				currRow = abs(i - MAX_ROWS) + '0';
				currPlace = currCol;
				currPlace += currRow;

				if (color == BLACK)
				{
					if (cur->getType() >= 'a' && cur->getType() <= 'z')
					{
						this->_currentTurn = BLACK;

						for (k = 0; k < ROWS; k++)
						{
							for (l = 0; l < COLS; l++)
							{
								curPiece = this->_board[k][l];

								currColPiece = l + 'a';
								currRowPiece = abs(k - MAX_ROWS) + '0';

								currPlacePiece = currColPiece;
								currPlacePiece += currRowPiece;

								currToPlace = currPlace;
								currToPlace += currPlacePiece;

								PlaceToCurr = currPlacePiece;
								PlaceToCurr += currPlace;

								if (dstPiece != nullptr)
								{
									dstPiece = nullptr;
								}

								if (curPiece != nullptr)
								{
									currPieceType = curPiece->getType();
									switch (toupper(currPieceType))
									{
									case 'K':
										dstPiece = new King(curPiece->getPlace(), curPiece->getColor(), curPiece->getType());
										break;
									case 'R':
										dstPiece = new Rook(curPiece->getPlace(), curPiece->getColor(), curPiece->getType());
										break;
									case 'N':
										dstPiece = new Knight(curPiece->getPlace(), curPiece->getColor(), curPiece->getType());
										break;
									case 'B':
										dstPiece = new Bishop(curPiece->getPlace(), curPiece->getColor(), curPiece->getType());
										break;
									case 'Q':
										dstPiece = new Queen(curPiece->getPlace(), curPiece->getColor(), curPiece->getType());
										break;
									case 'P':
										dstPiece = new Pawn(curPiece->getPlace(), curPiece->getColor(), curPiece->getType());
										break;
									}
								}

								if (cur->move(currToPlace, this) == VALID)
								{
									if (isCheck() != color)
									{
										checkCheckMate = false;
									}
									//

									MovePiece(PlaceToCurr);
									cur->setPlace(currPlace);

									this->_board[k][l] = dstPiece;

									if (!checkCheckMate)
									{
										this->_currentTurn = currTurn;
										return false;
									}

									cur = this->_board[i][j];
								}
							}
						}
					}
				}
				else if (color == WHITE)
				{
					if (cur->getType() >= 'A' && cur->getType() <= 'Z')
					{
						this->_currentTurn = WHITE;

						for (k = 0; k < ROWS; k++)
						{
							for (l = 0; l < COLS; l++)
							{
								curPiece = this->_board[k][l];

								currColPiece = l + 'a';
								currRowPiece = abs(k - MAX_ROWS) + '0';

								currPlacePiece = currColPiece;
								currPlacePiece += currRowPiece;

								currToPlace = currPlace;
								currToPlace += currPlacePiece;

								PlaceToCurr = currPlacePiece;
								PlaceToCurr += currPlace;

								if (dstPiece != nullptr)
								{
									dstPiece = nullptr;
								}
								
								if (curPiece != nullptr)
								{
									currPieceType = curPiece->getType();
									switch (toupper(currPieceType))
									{
									case 'K':
										dstPiece = new King(curPiece->getPlace(), curPiece->getColor(), curPiece->getType());
										break;
									case 'R':
										dstPiece = new Rook(curPiece->getPlace(), curPiece->getColor(), curPiece->getType());
										break;
									case 'N':
										dstPiece = new Knight(curPiece->getPlace(), curPiece->getColor(), curPiece->getType());
										break;
									case 'B':
										dstPiece = new Bishop(curPiece->getPlace(), curPiece->getColor(), curPiece->getType());
										break;
									case 'Q':
										dstPiece = new Queen(curPiece->getPlace(), curPiece->getColor(), curPiece->getType());
										break;
									case 'P':
										dstPiece = new Pawn(curPiece->getPlace(), curPiece->getColor(), curPiece->getType());
										break;
									}
								}

								if (cur->move(currToPlace, this) == VALID)
								{
									if (isCheck() != color)
									{
										checkCheckMate = false;
									}
									//

									MovePiece(PlaceToCurr);
									//cur->setPlace(currPlace);

									this->_board[k][l] = dstPiece;

									if (!checkCheckMate)
									{
										this->_currentTurn = currTurn;
										return false;
									}

									cur = this->_board[i][j];
								}
							}
						}
					}
				}
			}
		}
	}

	this->_currentTurn = currTurn;

	return true;
}

int Board::handleMove(string place)
{
	int moveCode = 0;
	int srcCol = 0, srcRow = 0;
	string piecePlace = "", newPlace = "", movPlace = "";

	int inBoundsCode = inBounds(place);
	//
	if (inBoundsCode != VALID) 
	{
		return inBoundsCode;
	}

	srcCol = place[0] - 'a';
	srcRow = abs(place[1] - '8');
	
	if (this->_board[srcRow][srcCol] != nullptr)
	{
		moveCode = this->_board[srcRow][srcCol]->move(place, this);
	}
	else
	{
		moveCode = WRONG_SOURCE; //2
	}

	if(moveCode < WRONG_SOURCE || moveCode > SAME_SOURCE_DESTINATION)
	{
		int color = isCheck();

		if (color != this->_currentTurn && color != NO_CHECK)
		{
			if (isCheckMate(color))
			{
				moveCode = VALID_CHECKMATE;
			}
			else
			{
				moveCode = VALID_CHECK; // 1
			}
		}
		else if(color == this->_currentTurn)
		{
			piecePlace = place[0];
			piecePlace += place[1];

			movPlace = place[2];
			movPlace += place[3];

			newPlace += movPlace;
			newPlace += piecePlace;
			MovePiece(newPlace);

			this->_board[srcRow][srcCol]->setPlace(piecePlace);
			
			if (this->_currentTurn == WHITE)
			{
				this->_currentTurn = BLACK;
			}
			else
			{
				this->_currentTurn = WHITE;
			}

			moveCode = SELF_CHECK; //4
		}

		if (this->_currentTurn == WHITE)
		{
			this->_currentTurn = BLACK;
		}
		else
		{
			this->_currentTurn = WHITE;
		}
	}

	return moveCode;
}

void Board::printBoard() const
{
	int i = 0, j = 0;

	for (i = 0; i < ROWS; i++)
	{
		for (j = 0; j < COLS; j++)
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

int Board::checkMoveInput(const string place)
{
	string srcSquare = "", destSquare = "";

	int inBoundsCode = inBounds(place);
	if (inBoundsCode != VALID)
	{
		return inBoundsCode;
	}

	srcSquare += place[0];
	srcSquare += place[1];
	destSquare += place[2];
	destSquare += place[3];

	// check if the color of the source square isn't equal to the current color player, that is, 
	// the source square doesn't have a piece of the current player:
	if (!CheckEmptyPlace(srcSquare) && PlaceColor(srcSquare) != getCurrentColor())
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

	// check if the source square is equal to the destination square:
	if (srcSquare == destSquare)
	{
		return SAME_SOURCE_DESTINATION; //7
	}

	return VALID;
}