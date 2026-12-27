#pragma once

#include "Piece.h"
#include "Board.h"

class Pawn : public Piece
{
public:
	Pawn(const std::string place, const int color, const char type);
	~Pawn();

	virtual int move(const std::string place, Board* b) override;
};