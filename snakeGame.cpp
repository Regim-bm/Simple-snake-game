#include <iostream>
#include <conio.h> //console input and output : This library gives you special functions to detect keyboard presses instantly, so the game continues running without stopping. 
// we are able to use two function that is from the library, eg) _kbhit() & 2) _getch()
#include <windows.h> // for sleep function, to slow down the game , This library gives access to Windows OS functions.
using namespace std;

bool gameMode1 = false;
bool gameMode2 = false;


bool gameOver; // set to true

// map dimension
const int width = 20;
const int height = 20;


// head position & fruits position & score
int x, y, fruitX, fruitY, score;

// snake's body
int tailX[100], tailY[100]; // array 
int nTail; // specify the length of the tail, we will use for loop for snake body



// direction change for thr snake
enum eDirection { STOP = 0 , LEFT, RIGHT , UP , DOWN};
eDirection dir; // variable that will hold the direction of the snake moving, allows the user to not press the key repetitively inorder for the snake to move in one direction.


void setUp() {
	gameOver = false;
	dir = STOP;
	x = width / 2;
	y = height / 2;
	fruitX = rand() % width;
	fruitY = rand() % height;
	score = 0;
	nTail = 0; // We need nTail = 0; to reset the tail length when the game starts, otherwise the snake tail will use random garbage values and break the game.
}

void draw() {
	system("cls");
	
//     how the map look:
// 	   #############
// 	   #           #
// 	   #           #
// 	   #           #
//     #############



	// upper end wall 
	for (int i = 0; i < width + 1; i++) {
		cout << "#";
	}
	cout << endl;

	// the map
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {

			// the left wall
			if (j == 0) {
				cout << "#";
			}


			if ( i == y && j == x){
				cout << "O"; // prints head of the snake
			}
			else if (i == fruitY && j == fruitX) { // prints fruit
				cout << "F";
			}
			else {
				bool printed = false;
				// prints the snake body that is not the head
				for (int k = 0 ; k < nTail ; k++){
					if (tailX[k] == j && tailY[k] == i) { // if arrayX = x cooridinate and arrayY = y cooridinate
						cout << "o";
						printed = true;
					}
				}
				if (!printed) {
					cout << " "; // if its not the head or fruit then there is nothing
				}
			}


			// the right wall
			if (j == width - 1) {
				cout << "#";
			}
		}
		cout << endl;
	}


	// lower end wall
	for (int i = 0; i < width + 1; i++) {
		cout << "#";
	}
	cout << endl;
	// print the score board
	cout << "Score:" << score << endl;
}
// synchronous dunction - dont block the program, its function for getting a character from a console window. eg) void input and void logic
void input() { 
	if (_kbhit()) { // check if keyboard key is pressed, it return boolean, if pressed - return positive number , else return 0.
		
		switch (_getch()) {
		// moving the snake
		case 'a':
			dir = LEFT;
			break;
		case 'd':
			dir = RIGHT;
			break;
		case 'w':
			dir = UP;
			break;
		case 's':
			dir = DOWN;
			break;

		// terminate the game
		case 'x':
			gameOver = true;
			break;
		}
	}

}

void logic() {
	// when we have a snake body, the second small body part that is beside the head should move to the head's previous position if the snake's head move/change direction
	// eg)    oooooooO   ->  ooooooo      ->    oooooo
	//                             O                 o (you can see the f(n-1) fwill move to f(n) and f(n-2) will move to f(n-1).
	//                                               O   
	
	// moves tail
	int previousX = tailX[0];
	int previousY = tailY[0];
	int previous2X, previous2Y;
	// make the first body(segment) follow the head
	tailX[0] = x;
	tailY[0] = y;

	// move all other tail segments
	for (int i = 1; i < nTail; i++) { // i starts from 1 because we already have head
		// remember the current postion of our second segment
		previous2X = tailX[i]; 
		previous2Y = tailY[i];
		// change them to previous position of the segment infront of them
		tailX[i] = previousX;
		tailY[i] = previousY;
		previousX = previous2X;
		previousY = previous2Y;
		

	}

	// moves head of the snake
	switch (dir) { // switches the direction variable, we created when press the keys
	//case STOP: // vscode automatically does this
		//break;
	case LEFT:
		x--; // changes the x coordinate
		break;
	case RIGHT:
		x++;
		break;
	case UP:
		y--;
		break;
	case DOWN:
		y++;
		break;
	default:
		break;
	}

	// --------------- GAMEMODE 1 : DIE WHEN HITTING WALL ---------------
	if (gameMode1 == true) {
		// gameover if the snake's head hit the wall
		if (x >= width || x < 0 || y >= height || y < 0) { // wall bounded by 0 to width-1 or height-1
			gameOver = true;
		}
	}


	// second gamemode the snake head goes through wall but comes out from the other side
	if (gameMode2 == true) {
		if (x >= width) x = 0;
		else if (x < 0) x = width - 1;

		if (y >= height) y = 0;
		else if (y < 0) y = height - 1;
	}

	// gameover if the snake head hits the body of the snake
	for (int i = 0; i < nTail; i++) {
		if (tailX[i] == x && tailY[i] == y) {
			gameOver = true;
		}
	}

	// if fruit is eaten by the snake
	if (x == fruitX && y == fruitY) {
		score += 10;
		// new fruit 
		fruitX = rand() % width;
		fruitY = rand() % height;
		// increase the body of the snake body 
		nTail++;
	}
}

int main() {
	cout << "gamemode 1: if the snake hits the wall , game over." << endl;
	cout << "gamemode 2: the snake can go through walls but emerges from the other side of the wall" << endl;
	cout << "gameMode 1 or gameMode 2 (press 1 or 2 )" << endl;
	int gameType;
	cin >> gameType;

	if (gameType == 1) {
		gameMode1 = true;
	}
	else if (gameType == 2) {
		gameMode2 = true;
	}
	else {
		cout << "you did not press the correct number! " << endl;
	}



	setUp();
	while (!gameOver) {
		draw();
		input();
		logic();
		Sleep(10);
	}

}