#pragma once

#include "Piece.h"
#include "Board.h"

class Bishop : public Piece
{
public:
	Bishop(const string place, const int color, const char type);
	~Bishop();

	virtual int move(const string place, Board* b) override;
};