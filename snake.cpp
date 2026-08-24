#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include <windows.h>
using namespace std;

enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };

// ------------------------------------
// Snake Class
// ------------------------------------
class Snake {
private:
    vector<pair<int, int>> body;
    Direction dir;
public:
    Snake(int initX, int initY, int length = 3) {
        dir = RIGHT;
        for (int i = 0; i < length; ++i)
            body.push_back({initX - i, initY});
    }
    void setDirection(Direction d) {
        // prevent reversing direction
        if ((dir == LEFT && d != RIGHT) || (dir == RIGHT && d != LEFT) ||
            (dir == UP && d != DOWN) || (dir == DOWN && d != UP))
            dir = d;
    }
    Direction getDirection() { return dir; }
    pair<int,int> getHead() { return body.front(); }
    vector<pair<int,int>> getBody() { return body; }
    void move(bool grow = false) {
        pair<int,int> head = body.front();
        switch (dir) {
            case LEFT:  head.first--;  break;
            case RIGHT: head.first++;  break;
            case UP:    head.second--; break;
            case DOWN:  head.second++; break;
            default: break;
        }
        body.insert(body.begin(), head);
        if (!grow)
            body.pop_back();
    }
    bool hitSelf() {
        pair<int,int> head = body.front();
        for(size_t i=1;i<body.size();i++)
            if(body[i]==head) return true;
        return false;
    }
    bool hitOther(const vector<pair<int,int>>& otherBody) {
        pair<int,int> head = body.front();
        for (auto s : otherBody)
            if (s == head) return true;
        return false;
    }
};

// ------------------------------------
// Food Class
// ------------------------------------
class Food {
private:
    pair<int,int> pos;
    int width, height;
public:
    Food(int w, int h) : width(w), height(h) { spawn(vector<pair<int,int>>()); }
    void spawn(const vector<pair<int,int>>& forbidden) {
        while (true) {
            // int x = rand() % width;
            // int y = rand() % height;
            int x = 1 + rand() % (width - 2);
			int y = 1 + rand() % (height - 2);

            bool bad = false;
            for (auto s : forbidden)
                if (s.first == x && s.second == y) { bad = true; break; }
            if (!bad) { pos = {x, y}; break; }
        }
    }
    pair<int,int> getPos() { return pos; }
};

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// ------------------------------------
// Game Class
// ------------------------------------
class Game {
private:
    static const int SNAKE_COUNT = 2; // single source of truth for how many snakes exist
    vector<Snake> snakes;
    Food food;
    int width, height;
    int score1, score2;
    bool gameOver;
    string loserMessage;

public:
    Game(int w=25, int h=20) : food(w, h), width(w), height(h) {
        snakes.push_back(Snake(w/3, h/2));       // Player 1
        snakes.push_back(Snake(2*w/3, h/2));     // Player 2
        score1 = 0; score2 = 0; gameOver = false;
    }

    void clearScreen() {
    	COORD coord = {0, 5};  // move cursor BELOW instructions
    	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
	}


    void draw() {
    clearScreen();
    
    // Border + Snake + Food Drawing
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (x == 0 || x == width-1 || y == 0 || y == height-1) {
                setColor(1); // Blue border
                cout << "#";
            }
            else if (x == food.getPos().first && y == food.getPos().second) {
                setColor(4); // Red food
                cout << "F";
            }
            else {
                bool snakePart = false;
                for (auto b : snakes[0].getBody()) {
                    if (b.first == x && b.second == y) {
                        setColor(2); // Green snake (Player 1)
                        cout << "O";
                        snakePart = true;
                        break;
                    }
                }
                if (!snakePart) {
                    for (auto b : snakes[1].getBody()) {
                        if (b.first == x && b.second == y) {
                            setColor(5); // Magenta snake (Player 2)
                            cout << "X";
                            snakePart = true;
                            break;
                        }
                    }
                }
                if (!snakePart) {
                    setColor(15); // Default white
                    cout << " ";
                }
            }
        }
        cout << "\n";
    }

    // Scoreboard text
    setColor(2);
    cout << "Player 1 Score: " << score1 << "   ";
    setColor(5);
    cout << "Player 2 Score: " << score2 << endl;
    if (gameOver) {
        setColor(4); // Red for Game Over
        cout << "GAME OVER! " << loserMessage << "  Press R to restart or X to exit.\n";
    }

    	setColor(15); // Reset color to white
	}


    void input() {
        while (_kbhit()) {
            int ch = _getch();
            if (ch == 224) { // arrow keys -> Player 1
                ch = _getch();
                switch (ch) {
                    case 72: snakes[0].setDirection(UP); break;     // UP
                    case 80: snakes[0].setDirection(DOWN); break;   // DOWN
                    case 75: snakes[0].setDirection(LEFT); break;   // LEFT
                    case 77: snakes[0].setDirection(RIGHT); break;  // RIGHT
                }
            } else {
                switch (ch) {
                    case 'w': case 'W': snakes[1].setDirection(UP); break;    // Player 2
                    case 's': case 'S': snakes[1].setDirection(DOWN); break;
                    case 'a': case 'A': snakes[1].setDirection(LEFT); break;
                    case 'd': case 'D': snakes[1].setDirection(RIGHT); break;
                    case 'r': case 'R': if (gameOver) restart(); break;
                    case 'x': case 'X': gameOver = true; break;
                }
            }
        }
    }

    void logic() {
        if (gameOver) return;

        snakes[0].move(); // Player 1 always moves
        if (snakes[0].getHead() == food.getPos()) {
            score1++;
            food.spawn(snakes[0].getBody());
            snakes[0].move(true);
        }

        snakes[1].move(); // Player 2 always moves
        if (snakes[1].getHead() == food.getPos()) {
            score2++;
            food.spawn(snakes[1].getBody());
            snakes[1].move(true);
        }

        auto head1 = snakes[0].getHead();
        auto head2 = snakes[1].getHead();
        bool p1Lost = head1.first <= 0 || head1.first >= width-1 || head1.second <= 0 || head1.second >= height-1 ||
                      snakes[0].hitSelf() || snakes[0].hitOther(snakes[1].getBody());
        bool p2Lost = head2.first <= 0 || head2.first >= width-1 || head2.second <= 0 || head2.second >= height-1 ||
                      snakes[1].hitSelf() || snakes[1].hitOther(snakes[0].getBody());

        if (p1Lost || p2Lost) {
            gameOver = true;
            if (p1Lost && p2Lost) loserMessage = "Both Player 1 and Player 2 lost!";
            else if (p1Lost) loserMessage = "Player 1 lost!";
            else loserMessage = "Player 2 lost!";
        }
    }

    void restart() {
        snakes.clear();
        snakes.push_back(Snake(width/3, height/2));
        snakes.push_back(Snake(2*width/3, height/2));
        score1 = 0; score2 = 0;
        food.spawn(snakes[0].getBody());
        gameOver = false;
        loserMessage = "";
    }

    void run() {
    system("cls");
    setColor(11);
    cout << "===================================================================\n";
    cout << "                        WELCOME TO SNAKE GAME\n";
    cout << "===================================================================\n";
    setColor(15);
    cout << "Player 1: Arrow Keys | Player 2: W/A/S/D | R to restart | X to exit\n";
    cout << "------------------------------------------------------------------\n";
    cout << "Press any key to start...";
    _getch();

    clearScreen(); // move below instructions

    while (true) {
        draw();       // draw grid starting below line 4
        input();      // handle keys
        logic();      // update snake + collisions

        if (gameOver) {
            draw();
            Sleep(300);
            cout << "Press R to Restart or X to Exit...\n";
            while (true) {
                if (_kbhit()) {
                    char ch = _getch();
                    if (ch == 'r' || ch == 'R') { restart(); break; }
                    else if (ch == 'x' || ch == 'X') return;
                }
            }
        }

        Sleep(100); // game speed
    }
}

};

// ------------------------------------
// Main Function
// ------------------------------------
int main() {
    srand((unsigned)time(0));
    Game game(25, 20);
    game.run();
    return 0;
}
