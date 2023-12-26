#pragma once

#include "Piece.h"
#include "Board.h"

class Rook : public Piece
{
private:
	bool _hasMoved;
	bool _onThreat;

public:
	Rook(const string place, const int color, const char type);
	~Rook();

	virtual void castle();
	virtual int move(const string place, Board& b) override = 0;
};