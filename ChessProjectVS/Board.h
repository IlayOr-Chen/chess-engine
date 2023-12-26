#pragma once

#include <string>
#include "Utils.h"

using namespace std;
class Utils;
class Piece;

#define ROWS 8
#define COLS 8
#define START_BOARD "rnbkqbnr#pp##ppp################################PPPPPPPPRNBKQBNR0"

enum Codes{
	VALID,
	VALID_CHECK,
	EMPTY_SOURCE,
	SAME_COLOR_DESTINATION,
	SELF_CHECK,
	INVALID_INDEXES,
	INVALID_MOVE,
	SAME_SOURCE_DESTINATION,
	VALID_CHECKMATE
};

enum Checks{
	NO_CHECK,
	BLACK_CHECK,
	WHITE_CHECK
};
			
enum Colors{
	WHITE,
	BLACK,
	NONE = -1
};

class Board
{
private:
	char _board[ROWS][COLS];
	int _current;

public:
	Board();
	~Board();
	char* getBoard() const;
	int getCurrentColor() const;
	bool CheckPlace(const string place) const;
	int PlaceColor(const string place) const;
	void SetBoard(const string board);
	void MovePiece(const string place, const char pieceType);
	static int inBounds(const string place);
	void printBoard() const;
	int isCheck() const;
};