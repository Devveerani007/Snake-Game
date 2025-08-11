#include<iostream>
#include<conio.h>
#include<windows.h>
#include<string>
using namespace std;

bool gameover;
const int width = 40, height = 20;
int x, y, fruitX, fruitY, score;
int tailX[100], tailY[100], ntail;
int highScore = 0;
enum direction{STOP=0, LEFT, RIGHT, UP, DOWN};
direction dir;

// UI Functions
void SetConsoleColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void GotoXY(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void ShowMainMenu() {
    system("cls");
    SetConsoleColor(14); // Yellow
    cout << "\n\n";
    cout << "  ╔══════════════════════════════════════╗\n";
    cout << "  ║          🐍 SNAKE GAME 🍎            ║\n";
    cout << "  ╚══════════════════════════════════════╝\n\n";
    
    SetConsoleColor(10); // Green
    cout << "  ┌────────────────────────────────────┐\n";
    cout << "  │            MAIN MENU               │\n";
    cout << "  └────────────────────────────────────┘\n\n";
    
    SetConsoleColor(15); // White
    cout << "  [1] Start New Game\n";
    cout << "  [2] View High Score: " << highScore << "\n";
    cout << "  [3] How to Play\n";
    cout << "  [4] Exit Game\n\n";
    
    SetConsoleColor(11); // Light Blue
    cout << "  Enter your choice (1-4): ";
    SetConsoleColor(15);
}

void ShowInstructions() {
    system("cls");
    SetConsoleColor(14); // Yellow
    cout << "\n  ╔══════════════════════════════════════╗\n";
    cout << "    ║            HOW TO PLAY               ║\n";
    cout << "    ╚══════════════════════════════════════╝\n\n";
    
    SetConsoleColor(15); // White
    cout << "  🎮 CONTROLS:\n";
    cout << "     W - Move Up\n";
    cout << "     A - Move Left\n";
    cout << "     S - Move Down\n";
    cout << "     D - Move Right\n";
    cout << "     X - Quit Game\n\n";
    
    cout << "  🎯 OBJECTIVE:\n";
    cout << "     • Eat the fruit (F) to grow longer\n";
    cout << "     • Avoid hitting walls or yourself\n";
    cout << "     • Each fruit gives you 10 points\n\n";
    
    cout << "  🐍 SYMBOLS:\n";
    cout << "     O - Snake Head\n";
    cout << "     o - Snake Body\n";
    cout << "     F - Fruit\n";
    cout << "     # - Walls\n\n";
    
    SetConsoleColor(11);
    cout << "  Press any key to return to main menu...";
    _getch();
}

void ShowGameOverScreen() {
    system("cls");
    SetConsoleColor(12); // Red
    cout << "\n\n";
    cout << "  ╔══════════════════════════════════════╗\n";
    cout << "  ║            GAME OVER!                ║\n";
    cout << "  ╚══════════════════════════════════════╝\n\n";
    
    SetConsoleColor(15); // White
    cout << "  Final Score: " << score << "\n";
    
    if (score > highScore) {
        highScore = score;
        SetConsoleColor(10); // Green
        cout << "  🎉 NEW HIGH SCORE! 🎉\n";
    }
    
    SetConsoleColor(11);
    cout << "\n  Press any key to return to main menu...";
    _getch();
}

void Setup() {
    gameover = false;
    dir = STOP;
    x = width/2;
    y = height/2;
    fruitX = rand() % width;
    fruitY = rand() % height;
    score = 0;
    ntail = 0;
}

void Draw() {
    system("cls");
    
    // Game title and score
    SetConsoleColor(14);
    cout << "  🐍 SNAKE GAME";
    GotoXY(25, 0);
    cout << "Score: " << score;
    GotoXY(40, 0);
    cout << "High Score: " << highScore << "\n";
    
    SetConsoleColor(8); // Gray for borders
    // Top border
    for(int i = 0; i < width + 2; i++) {
        cout << "#";
    }
    cout << endl;
    
    // Game area
    for(int i = 0; i < height; i++) {
        for(int j = 0; j < width; j++) {
            if(j == 0) {
                SetConsoleColor(8);
                cout << "#";
            }
            
            if(i == y && j == x) {
                SetConsoleColor(10); // Green for snake head
                cout << "O";
            }
            else if(i == fruitY && j == fruitX) {
                SetConsoleColor(12); // Red for fruit
                cout << "F";
            }
            else {
                bool print = false;
                for(int k = 0; k < ntail; k++) {
                    if(tailX[k] == j && tailY[k] == i) {
                        SetConsoleColor(2); // Dark green for body
                        cout << "o";
                        print = true;
                        break;
                    }
                }
                if(!print) {
                    cout << " ";
                }
            }
            
            if(j == width - 1) {
                SetConsoleColor(8);
                cout << "#";
            }
        }
        cout << endl;
    }
    
    // Bottom border
    SetConsoleColor(8);
    for(int i = 0; i < width + 2; i++) {
        cout << "#";
    }
    cout << endl;
    
    // Game info
    SetConsoleColor(11);
    cout << "Controls: W(Up) A(Left) S(Down) D(Right) X(Quit)";
    SetConsoleColor(15);
}

void Input() {
    if(_kbhit()) {
        switch(_getch()) {
            case 'a': case 'A':
                if(dir != RIGHT) dir = LEFT;
                break;
            case 'd': case 'D':
                if(dir != LEFT) dir = RIGHT;
                break;
            case 'w': case 'W':
                if(dir != DOWN) dir = UP;
                break;
            case 's': case 'S':
                if(dir != UP) dir = DOWN;
                break;
            case 'x': case 'X':
                gameover = true;
                break;
        }
    }
}

void Logic() {
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;
    tailX[0] = x;
    tailY[0] = y;
    
    for(int i = 1; i < ntail; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }
    
    switch(dir) {
        case LEFT:  x--; break;
        case RIGHT: x++; break;
        case UP:    y--; break;
        case DOWN:  y++; break;
        default: break;
    }
    
    // Wall collision
    if(x >= width || x < 0 || y >= height || y < 0) {
        gameover = true;
    }
    
    // Self collision
    for(int i = 0; i < ntail; i++) {
        if(tailX[i] == x && tailY[i] == y) {
            gameover = true;
        }
    }
    
    // Fruit collision
    if(x == fruitX && y == fruitY) {
        score += 10;
        fruitX = rand() % width;
        fruitY = rand() % height;
        ntail++;
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    //srand(time(0));
    
    while(true) {
        ShowMainMenu();
        char choice = _getch();
        
        switch(choice) {
            case '1':
                Setup();
                while(!gameover) {
                    Draw();
                    Input();
                    Logic();
                    Sleep(150); // Game speed
                }
                ShowGameOverScreen();
                break;
                
            case '2':
                system("cls");
                SetConsoleColor(14);
                cout << "\n\n  Current High Score: " << highScore << "\n\n";
                SetConsoleColor(11);
                cout << "  Press any key to continue...";
                _getch();
                break;
                
            case '3':
                ShowInstructions();
                break;
                
            case '4':
                SetConsoleColor(10);
                cout << "\n\n  Thanks for playing! Goodbye! 🐍\n\n";
                SetConsoleColor(15);
                return 0;
                
            default:
                SetConsoleColor(12);
                cout << "\n  Invalid choice! Please try again.";
                Sleep(1000);
                break;
        }
    }
    
    return 0;
}