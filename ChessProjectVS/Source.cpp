#include "Pipe.h"
#include <iostream>
#include <thread>
#include "Board.h"
#include "Piece.h"

using std::cout;
using std::endl;
using std::string;

/*
Entry point of the chess backend.
Connects to the graphics frontend via Named Pipe, sends the initial board state,
and processes incoming moves until the user quits.
input: none.
output: 0 on normal exit.
*/
int main()
{
	Pipe p;
	bool isConnect = p.connect();

	string ans;
	while (!isConnect)
	{
		cout << "cant connect to graphics" << endl;
		cout << "Do you try to connect again or exit? (0-try again, 1-exit)" << endl;
		std::cin >> ans;

		if (ans == "0")
		{
			cout << "trying connect again.." << endl;
			Sleep(5000);
			isConnect = p.connect();
		}
		else
		{
			p.close();
			return 0;
		}
	}

	Board b;
	char msgToGraphics[1024];
	char* boardStr = b.getBoard();

	// Copy initial board string according to the protocol and free the buffer.
	strcpy_s(msgToGraphics, boardStr);
	delete[] boardStr;

	p.sendMessageToGraphics(msgToGraphics); // send the board string
	b.printBoard();

	// get message from graphics
	string msgFromGraphics = p.getMessageFromGraphics();

	while (msgFromGraphics != "quit")
	{
		// Process the move and build the 2-char response code ("X\0").
		msgToGraphics[0] = (char)(b.handleMove(msgFromGraphics) + '0');
		msgToGraphics[1] = 0;

		// return result to graphics
		p.sendMessageToGraphics(msgToGraphics);

		// get message from graphics
		msgFromGraphics = p.getMessageFromGraphics();
	}

	p.close();
	return 0;
}