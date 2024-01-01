/*
This file servers as an example of how to use Pipe.h file.
It is recommended to use the following code in your project,
in order to read and write information from and to the Backend
*/

#include "Pipe.h"
#include <iostream>
#include <thread>
#include "Board.h"
#include "Piece.h"

using std::cout;
using std::endl;
using std::string;


void main()
{
	srand(time_t(NULL));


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
			return;
		}
	}

	Board b;
	char msgToGraphics[1024];
	char* boardStr = nullptr;
	int moveCode = 0;
	// msgToGraphics should contain the board string accord the protocol
	// YOUR CODE

	//strcpy_s(msgToGraphics, boardStr);
	//delete boardStr;

	//p.sendMessageToGraphics(msgToGraphics);   // send the board string
	//b.printBoard();

	// get message from graphics
	//string msgFromGraphics = p.getMessageFromGraphics();
	string msgFromGraphics = "";

	while (msgFromGraphics != "quit")
	{
		// should handle the string the sent from graphics
		// according the protocol. Ex: e2e4           (move e2 to e4)

		// YOUR CODE
		

		//
		if (moveCode == VALID)
		{
			cout << endl;
			boardStr = b.getBoard();
			strcpy_s(msgToGraphics, boardStr);
			delete boardStr;

			p.sendMessageToGraphics(msgToGraphics);   // send the board string
			b.printBoard();
		}

		msgFromGraphics = p.getMessageFromGraphics();

		moveCode = b.handleMove(msgFromGraphics);

		/******* JUST FOR EREZ DEBUGGING ******/
		//int r = rand() % 10; // just for debugging......
		msgToGraphics[0] = (char)(moveCode + '0');
		msgToGraphics[1] = 0;
		/******* JUST FOR EREZ DEBUGGING ******/

		// return result to graphics		
		p.sendMessageToGraphics(msgToGraphics);
	}

	p.close();
	return;
}

//void main()
//{
//	string input;
//	Board b;
//	char msgToGraphics[1024];
//	char* boardStr = new char[STRING_SIZE];
//	int moveCode = 0;
//	
//	while (moveCode != VALID_CHECKMATE)
//	{
//		// should handle the string the sent from graphics
//		// according the protocol. Ex: e2e4           (move e2 to e4)
//	
//		// YOUR CODE
//		boardStr = b.getBoard();
//		strcpy_s(msgToGraphics, boardStr);
//		delete[] boardStr;
//
//		b.printBoard();
//
//		cin >> input;
//
//		if (input == "0")
//		{
//			break;
//		}
//		
//		moveCode = b.handleMove(input);
//
//		if (moveCode > VALID_CHECK && moveCode < VALID_CHECKMATE)
//		{
//			cout << "Error code: " << moveCode << endl;
//		}
//		cout << endl;
//	}
//	
//	return;
//
//}