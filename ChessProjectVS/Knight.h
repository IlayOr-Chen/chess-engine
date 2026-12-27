#pragma once

#include "Piece.h"
#include "Board.h"

class Knight : public Piece
{
public:
	Knight(const std::string place, const int color, const char type);
	~Knight();

	virtual int move(const std::string place, Board* b) override;
};