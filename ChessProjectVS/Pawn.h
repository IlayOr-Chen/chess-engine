#pragma once

#include "Piece.h"
#include "Board.h"

class Pawn : public Piece
{
private:
	bool _hasMoved;

public:
	Pawn(const string place, const int color, const char type);
	~Pawn();

	virtual int move(const string place, Board* b) override;
};