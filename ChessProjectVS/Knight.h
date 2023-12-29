#pragma once

#include "Piece.h"
#include "Board.h"

class Knight : public Piece
{
public:
	Knight(const string place, const int color, const char type);
	~Knight();

	virtual int move(const string place, Board* b) override;
};