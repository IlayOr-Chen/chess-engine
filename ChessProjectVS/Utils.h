#pragma once
#include "Board.h"
#include "Piece.h"
#include <string>

using namespace std;

class Board;
class Piece;

class Utils
{
public:
	static int checkMove(const Piece* p, const string place, const Board b);
	static int checkMoveInput(const string place, const Board b);

};
