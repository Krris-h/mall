#ifndef GAMING_H
#define GAMING_H

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include <windows.h>
using namespace std;

// ========================================
// COLOR FUNCTION
// ========================================
void setColor(int color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// ========================================
// TIC TAC TOE
// ========================================
void showBoard(char board[3][3])
{
    cout << "\n";

    for(int i=0;i<3;i++)
    {
        cout << " ";

        for(int j=0;j<3;j++)
        {
            if(board[i][j]=='X')
            {
                setColor(12);
                cout << board[i][j];
                setColor(7);
            }
            else if(board[i][j]=='O')
            {
                setColor(11);
                cout << board[i][j];
                setColor(7);
            }
            else
            {
                cout << board[i][j];
            }

            if(j<2) cout << " | ";
        }

        cout << "\n";

        if(i<2) cout << "---|---|---\n";
    }

    cout << "\n";
}

bool checkWin(char board[3][3], char p)
{
    for(int i=0;i<3;i++)
    {
        if(board[i][0]==p && board[i][1]==p && board[i][2]==p) return true;
        if(board[0][i]==p && board[1][i]==p && board[2][i]==p) return true;
    }

    if(board[0][0]==p && board[1][1]==p && board[2][2]==p) return true;
    if(board[0][2]==p && board[1][1]==p && board[2][0]==p) return true;

    return false;
}

int smartMove(char board[3][3])
{
    for(int pos=1; pos<=9; pos++)
    {
        int r=(pos-1)/3;
        int c=(pos-1)%3;

        if(board[r][c]!='X' && board[r][c]!='O')
        {
            char temp=board[r][c];
            board[r][c]='O';

            if(checkWin(board,'O'))
            {
                board[r][c]=temp;
                return pos;
            }

            board[r][c]=temp;
        }
    }

    for(int pos=1; pos<=9; pos++)
    {
        int r=(pos-1)/3;
        int c=(pos-1)%3;

        if(board[r][c]!='X' && board[r][c]!='O')
        {
            char temp=board[r][c];
            board[r][c]='X';

            if(checkWin(board,'X'))
            {
                board[r][c]=temp;
                return pos;
            }

            board[r][c]=temp;
        }
    }

    if(board[1][1]=='5') return 5;

    while(true)
    {
        int move=rand()%9+1;
        int r=(move-1)/3;
        int c=(move-1)%3;

        if(board[r][c]!='X' && board[r][c]!='O')
            return move;
    }
}

void ticTacToeAI()
{
    char board[3][3]={
        {'1','2','3'},
        {'4','5','6'},
        {'7','8','9'}
    };

    int move;
    char player='X';

    for(int turn=0; turn<9; turn++)
    {
        showBoard(board);

        if(player=='X')
        {
            cout << "Your Turn (X): ";
            cin >> move;
        }
        else
        {
            move=smartMove(board);
            cout << "Computer Chose: " << move << "\n";
        }

        int r=(move-1)/3;
        int c=(move-1)%3;

        if(board[r][c]=='X' || board[r][c]=='O')
        {
            if(player=='X')
            {
                cout << "Invalid Move!\n";
                turn--;
            }
            continue;
        }

        board[r][c]=player;

        if(checkWin(board,player))
        {
            showBoard(board);

            if(player=='X')
                cout << "You Win!\n";
            else
                cout << "Smart AI Wins!\n";

            return;
        }

        player=(player=='X')?'O':'X';
    }

    showBoard(board);
    cout << "Match Draw!\n";
}

void ticTacToe2Player()
{
    char board[3][3]={
        {'1','2','3'},
        {'4','5','6'},
        {'7','8','9'}
    };

    int move;
    char player='X';

    for(int turn=0; turn<9; turn++)
    {
        showBoard(board);

        cout << "Player " << player << " Turn: ";
        cin >> move;

        int r=(move-1)/3;
        int c=(move-1)%3;

        if(board[r][c]=='X' || board[r][c]=='O')
        {
            cout << "Invalid Move!\n";
            turn--;
            continue;
        }

        board[r][c]=player;

        if(checkWin(board,player))
        {
            showBoard(board);
            cout << "Player " << player << " Wins!\n";
            return;
        }

        player=(player=='X')?'O':'X';
    }

    showBoard(board);
    cout << "Match Draw!\n";
}

void ticTacToe()
{
    int choice;

    cout << "\n===== TIC TAC TOE =====\n";
    cout << "1. Smart AI Mode (Rs.50)\n";
    cout << "2. 2 Player Mode (Rs.100)\n";
    cout << "Enter Choice: ";
    cin >> choice;

    ofstream file("gaming.txt",ios::app);

    if(choice==1)
    {
        cout << "\nFee Paid Rs.50\n";
        file << "TicTacToe Smart AI : 50\n";
        ticTacToeAI();
    }
    else if(choice==2)
    {
        cout << "\nFee Paid Rs.100\n";
        file << "TicTacToe 2 Player : 100\n";
        ticTacToe2Player();
    }
    else
    {
        cout << "Invalid Choice!\n";
    }

    file.close();
}

// ========================================
// SNAKE GAME
// ========================================

int width=30,height=20;
int x,y,fruitX,fruitY,score;
int tailX[200],tailY[200];
int nTail;
bool gameOver;

enum eDirection {STOP=0,LEFT,RIGHT,UP,DOWN};
eDirection dir;

void hideCursor()
{
    HANDLE h=GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize=1;
    info.bVisible=false;
    SetConsoleCursorInfo(h,&info);
}

void setupSnake()
{
    gameOver=false;
    dir=STOP;
    x=width/2;
    y=height/2;
    fruitX=rand()%width;
    fruitY=rand()%height;
    score=0;
    nTail=0;
}

void drawSnake()
{
    HANDLE h=GetStdHandle(STD_OUTPUT_HANDLE);

    COORD pos={0,0};
    SetConsoleCursorPosition(h,pos);

    for(int i=0;i<width+2;i++) cout<<char(219);
    cout<<endl;

    for(int i=0;i<height;i++)
    {
        for(int j=0;j<width;j++)
        {
            if(j==0) cout<<char(219);

            if(i==y && j==x)
            {
                setColor(10);
                cout<<"O";
                setColor(7);
            }
            else if(i==fruitY && j==fruitX)
            {
                setColor(12);
                cout<<"@";
                setColor(7);
            }
            else
            {
                bool print=false;

                for(int k=0;k<nTail;k++)
                {
                    if(tailX[k]==j && tailY[k]==i)
                    {
                        setColor(2);
                        cout<<"o";
                        setColor(7);
                        print=true;
                    }
                }

                if(!print) cout<<" ";
            }

            if(j==width-1) cout<<char(219);
        }

        cout<<endl;
    }

    for(int i=0;i<width+2;i++) cout<<char(219);

    cout<<"\nScore : "<<score;
    cout<<"\nUse W A S D Keys | X = Exit\n";
}

void inputSnake()
{
    if(_kbhit())
    {
        switch(_getch())
        {
            case 'a':
            case 'A': dir=LEFT; break;

            case 'd':
            case 'D': dir=RIGHT; break;

            case 'w':
            case 'W': dir=UP; break;

            case 's':
            case 'S': dir=DOWN; break;

            case 'x':
            case 'X': gameOver=true; break;
        }
    }
}

void logicSnake()
{
    int prevX=tailX[0];
    int prevY=tailY[0];
    int prev2X,prev2Y;

    tailX[0]=x;
    tailY[0]=y;

    for(int i=1;i<nTail;i++)
    {
        prev2X=tailX[i];
        prev2Y=tailY[i];

        tailX[i]=prevX;
        tailY[i]=prevY;

        prevX=prev2X;
        prevY=prev2Y;
    }

    switch(dir)
    {
        case LEFT: x--; break;
        case RIGHT: x++; break;
        case UP: y--; break;
        case DOWN: y++; break;
        default: break;
    }

    if(x>=width) x=0;
    else if(x<0) x=width-1;

    if(y>=height) y=0;
    else if(y<0) y=height-1;

    for(int i=0;i<nTail;i++)
        if(tailX[i]==x && tailY[i]==y)
            gameOver=true;

    if(x==fruitX && y==fruitY)
    {
        score+=10;
        fruitX=rand()%width;
        fruitY=rand()%height;
        nTail++;
        Beep(900,80);
    }
}

void snakeGame()
{
    cout << "\nFee Paid Rs.50\n";

    ofstream file("gaming.txt",ios::app);
    file << "Snake Game : 50\n";
    file.close();

    hideCursor();
    setupSnake();

    while(!gameOver)
    {
        drawSnake();
        inputSnake();
        logicSnake();
        Sleep(85);
    }

    cout << "\n\nGame Over!";
    cout << "\nFinal Score : " << score << endl;

    system("pause");
}

// ========================================
// MAIN MENU
// ========================================
void gamingZone()
{
    srand(time(0));

    int choice;

    cout << "\n========= GAMING ZONE =========\n";
    cout << "1. Tic-Tac-Toe\n";
    cout << "2. Snake Game\n";
    cout << "Enter Choice: ";
    cin >> choice;

    switch(choice)
    {
        case 1: ticTacToe(); break;
        case 2: snakeGame(); break;
        default: cout << "Invalid Choice!\n";
    }
}

#endif