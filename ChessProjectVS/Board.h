#pragma once

#include <string>
#include "Piece.h"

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
	Piece* _lastCaptured; // temporarily holds a captured piece until the move is finalized
	int _currentTurn; // the current turn (indicates which player starts) - 0 or 1

public:
	Board();
	~Board();

	void SetBoard(const std::string board);
	char* getBoard() const;
	int getCurrentColor() const;

	bool CheckEmptyPlace(const std::string place) const;
	int PlaceColor(const std::string place) const;
	void printBoard() const;

	int isCheck();
	bool isCheckMate(const int color);

	int handleMove(std::string place);

	void MovePiece(const std::string place);
	void undoMove(const std::string place, Piece* capturedPiece);
	int checkMoveInput(const std::string place);
	static void extract(int& row, int& col, const std::string place);
};