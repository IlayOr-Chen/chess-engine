#pragma once

#include <string>
#include "Utils.h"
#include "Piece.h"

using namespace std;
class Utils;
class Piece;

#define STRING_SIZE 66
#define ROWS 8
#define COLS 8
#define START_BOARD "rnbkqbnr#pp##ppp################################PPPPPPPPRNBKQBNR0"
#define PLUS_CHARS 2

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
	int isCheck() const;

	static int inBounds(const string place);
	int handleMove(string place);

	void MovePiece(const string place, const char pieceType);
	int checkMoveInput(const string place);
};