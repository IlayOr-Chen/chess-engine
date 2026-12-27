#pragma once

#include "Piece.h"

class King : public Piece
{
public:
	King(const std::string place, const int color, const char type);
	~King();

	virtual int move(const std::string place, Board* b) override;
};