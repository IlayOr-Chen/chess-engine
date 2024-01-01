#pragma once

#include <string>
#include "Piece.h"

using namespace std;
class Piece;

#define STRING_SIZE 66
#define ROWS 8
#define COLS 8
#define START_BOARD "rnbqkbnrpppppppp################################PPPPPPPPRNBQKBNR0"
#define PLUS_CHARS 2
#define MAX_ROWS 8

enum Codes{
	VALID,
	VALID_CHECK,
	WRONG_SOURCE,
	SAME_COLOR_DESTINATION,
	SELF_CHECK,
	INVALID_INDEXES,
	INVALID_MOVE,
	SAME_SOURCE_DESTINATION,
	VALID_CHECKMATE
};

enum KingsCheck {
	WHITE_KING_CHECK,
	BLACK_KING_CHECK,
	NO_CHECK = -1
};
			
enum Colors{
	WHITE,
	BLACK,
	NONE = -1
};

class Board
{
private:
	Piece* _board[ROWS][COLS];
	int _currentTurn; // the current turn (indicates which player starts) - 0 or 1

public:
	Board();
	~Board();

	void SetBoard(const string board);
	char* getBoard() const;
	int getCurrentColor() const;

	bool CheckEmptyPlace(const string place) const;
	int PlaceColor(const string place) const;
	void printBoard() const;

	int isCheck();
	bool isCheckMate(const int color);

	static int inBounds(const string place);
	int handleMove(string place);

	void MovePiece(const string place);
	int checkMoveInput(const string place);
	static void extract(int& row, int& col, const string place);
};