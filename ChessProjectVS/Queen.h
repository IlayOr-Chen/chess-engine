#pragma once

#include "Piece.h"
#include "Board.h"

class Queen : public Piece
{
public:
	Queen(const string place, const int color, const char type);
	~Queen();

	virtual int move(const string place, Board* b) override;
};