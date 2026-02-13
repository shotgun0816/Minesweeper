#include <iostream>
#include <windows.h>

using namespace std;

char minefield[10][10]={{'*','*','*','*','*','*','*','*','*','*'},
                        {'*','*','*','*','*','*','*','*','*','*'},
                        {'*','*','*','*','*','*','*','*','*','*'},
                        {'*','*','*','*','*','*','*','*','*','*'},
                        {'*','*','*','*','*','*','*','*','*','*'},
                        {'*','*','*','*','*','*','*','*','*','*'},
                        {'*','*','*','*','*','*','*','*','*','*'},
                        {'*','*','*','*','*','*','*','*','*','*'},
                        {'*','*','*','*','*','*','*','*','*','*'},
                        {'*','*','*','*','*','*','*','*','*','*'}};

char display[10][10]={{'*','*','*','*','*','*','*','*','*','*'},
                      {'*','*','*','*','*','*','*','*','*','*'},
                      {'*','*','*','*','*','*','*','*','*','*'},
                      {'*','*','*','*','*','*','*','*','*','*'},
                      {'*','*','*','*','*','*','*','*','*','*'},
                      {'*','*','*','*','*','*','*','*','*','*'},
                      {'*','*','*','*','*','*','*','*','*','*'},
                      {'*','*','*','*','*','*','*','*','*','*'},
                      {'*','*','*','*','*','*','*','*','*','*'},
                      {'*','*','*','*','*','*','*','*','*','*'}};

int enter_x, enter_y, safe=0;
bool win=true;

void ready_mines() {
    srand(time(NULL));
    int mines=15, x_axis, y_axis, display_count=0;
    while (mines!=0) {
        x_axis=rand()%10;
        y_axis=rand()%10;
        while (minefield[y_axis][x_axis]!='*') {
            x_axis=rand()%10;
            y_axis=rand()%10;
        }
        minefield[y_axis][x_axis]='X';
        mines--;
    }
    cout << "    0  1  2  3  4  5  6  7  8  9" << endl << "   ----------------------------" << endl;
    for (int i=0; i<10; i++) {
        cout << display_count << " | ";
        for (int j=0; j<10; j++) {
            cout << display[i][j] << "  ";
        }
        cout << endl;
        display_count++;
    }
}

void detect() {
    int temp_x, temp_y, mine_count=0;
    for (int i=0; i<10; i++) {
        for (int j=0; j<10; j++) {
            if (minefield[i][j]=='*') {
                safe++;
            }
        }
    }
    for (int i=0; i<10; i++) {
        for (int j=0; j<10; j++) {
            temp_x=j;
            temp_y=i;
            if (minefield[temp_y][temp_x]=='*') {
                for (int y=temp_y-1; y<=temp_y+1; y++) {
                    for (int x=temp_x-1; x<=temp_x+1; x++) {
                        if (y>=0 && y<10 && x>=0 && x<10) {
                            if (minefield[y][x]=='X') {
                                mine_count++;
                            }
                        }
                    }
                }
                minefield[temp_y][temp_x]=mine_count+'0';
                mine_count=0;
            }
        }
    }
}

void coordinates() {
    cout << "Please enter the coordinates (0-9): ";
    cin >> enter_x >> enter_y;
    while (display[enter_y][enter_x]!='*') {
        cout << "The spot was selected already. Please enter another spot: ";
        cin >> enter_x >> enter_y;
    }
    cout << endl;
}

void check() {
    int display_count=0;
    display[enter_y][enter_x]=minefield[enter_y][enter_x];
    if (minefield[enter_y][enter_x]=='X') {
        win=false;
    }
    cout << "    0  1  2  3  4  5  6  7  8  9" << endl << "   ----------------------------" << endl;
    for (int i=0; i<10; i++) {
        cout << display_count << " | ";
        for (int j=0; j<10; j++) {
            cout << display[i][j] << "  ";
        }
        cout << endl;
        display_count++;
    }
}

int main() {
    cout << "Welcome to Minesweeper!" << endl << endl;
   ready_mines();
   detect();
   while (win==true) {
    cout << endl;
    coordinates();
    check();
    Sleep(1500);
   }
   if (safe==0) {
    cout << "You win!";
   } else {
    cout << "You lose...";
   }
   return 0;
}