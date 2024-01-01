#pragma once

#include "Piece.h"

class King : public Piece
{
public:
	King(const string place, const int color, const char type);
	~King();

	virtual int move(const string place, Board* b) override;
};