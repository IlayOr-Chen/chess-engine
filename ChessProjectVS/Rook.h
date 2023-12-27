#pragma once

#include "Piece.h"
#include "Board.h"

class Rook : public Piece
{
public:
	Rook(const string place, const int color, const char type);
	~Rook();

	virtual int move(const string place, Board* b) override;
};