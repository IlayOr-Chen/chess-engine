#pragma once

#include "Piece.h"

class King : public Piece
{
private:
	bool _hasMoved;
	bool _onThreat;

public:
	King(const string place, const int color, const char type);
	~King();

	virtual void castle();
	virtual int move(const string place, Board& b) override = 0;

};