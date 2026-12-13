#include <iostream> 

#include <conio.h> 

#include <windows.h> 

#include <fstream> 

#include <string> 

 

using namespace std; 

 

#define KEY_ARROW_DOWN 80 

#define KEY_ARROW_UP 72 

#define KEY_ARROW_RIGHT 77 

#define KEY_ARROW_LEFT 75 

#define KEY_ENTER 13 

#define KEY_ESC 27 

#define MENU_LEN 4 

 

HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE); 

 

void draw_frame(short x1, short y1, short x2, short y2, WORD a) { 

    COORD leftTopFrame; 

    COORD rightBottomFrame; 

    leftTopFrame.X = x1; 

    leftTopFrame.Y = y1; 

    rightBottomFrame.X = x2; 

    rightBottomFrame.Y = y2; 

 

    int lenX = rightBottomFrame.X - leftTopFrame.X - 2; 

    int lenY = rightBottomFrame.Y - leftTopFrame.Y - 2; 

    COORD copy = leftTopFrame; 

    unsigned char f; 

    SetConsoleTextAttribute(hStdOut, a); 

    SetConsoleCursorPosition(hStdOut, copy); 

    f = 0xDA; 

    cout << f; 

    f = 0xC4; 

    for (int i = 0; i < lenX; i++) 

    { 

        cout << f; 

    } 

    f = 0xBF; 

    cout << f; 

    copy.X = rightBottomFrame.X - 1; 

    for (int i = 0; i < lenY; i++) 

    { 

        f = 0xB3; 

        copy.Y++; 

        SetConsoleCursorPosition(hStdOut, copy); 

        cout << f; 

    } 

    copy.Y++; 

    SetConsoleCursorPosition(hStdOut, copy); 

    f = 0xD9; 

    cout << f; 

    copy = leftTopFrame; 

    for (int i = 0; i < lenY; i++) { 

        f = 0xB3; 

        copy.Y++; 

        SetConsoleCursorPosition(hStdOut, copy); 

        cout << f; 

    } 

    copy.Y++; 

    SetConsoleCursorPosition(hStdOut, copy); 

    f = 0xC0; 

    cout << f; 

 

    for (int i = 0; i < lenX; i++) { 

        f = 0xC4; 

        cout << f; 

    } 

    cout << endl; 

} 

void font(int size, int x, int y) { 

    static CONSOLE_FONT_INFOEX  fontex; 

    fontex.cbSize = sizeof(CONSOLE_FONT_INFOEX); 

    GetCurrentConsoleFontEx(hStdOut, 0, &fontex); 

    fontex.FontWeight = size; 

    fontex.dwFontSize.X = x; 

    fontex.dwFontSize.Y = y; 

    SetCurrentConsoleFontEx(hStdOut, NULL, &fontex); 

} 

void main_menu(); 

 

class Logic { 

    COORD mapcoord; 

    char** mapp; 

    ifstream fileIn; 

    int way_to_win; 

    int all_box; 

public: 

    Logic() { 

        mapcoord = { 0,0 }; 

        way_to_win = 4; 

        all_box = way_to_win; 

        mapp = new char* [15]; 

        for (int i = 0; i < 15; i++) 

            mapp[i] = new char[47]; 

        fileIn.open("map.txt"); 

        if (!fileIn.is_open()) 

            cout << "El problema!"; 

 

        for (int i = 0; i < 15; i++) 

            for (int j = 0; j < 47; j++) 

                fileIn >> mapp[i][j]; 

        fileIn.close(); 

    } 

    Logic(string lvl, int box) { 

        mapcoord = { 2,2 }; 

        way_to_win = box; 

        all_box = way_to_win; 

        mapp = new char* [15]; 

        for (int i = 0; i < 15; i++) 

            mapp[i] = new char[47]; 

        fileIn.open(lvl); 

        if (!fileIn.is_open()) 

            cout << "El problema!"; 

 

        for (int i = 0; i < 15; i++) 

            for (int j = 0; j < 47; j++) 

                fileIn >> mapp[i][j]; 

        fileIn.close(); 

    } 

    ~Logic() { 

        for (int i = 0; i < 15; i++) 

            delete[] mapp[i]; 

        delete[] mapp; 

    } 

    void draw_map() { 

 

        COORD position = mapcoord; 

 

        SetConsoleCursorPosition(hStdOut, position); 

        for (int k = 0; k < 15; k++) { 

 

            for (int j = 0; j < 47; j++) { 

                if (mapp[k][j] == '.') { 

                    SetConsoleTextAttribute(hStdOut, 15); 

                    cout << ' '; 

                } 

                if (mapp[k][j] == '*') { 

                    SetConsoleTextAttribute(hStdOut, FOREGROUND_GREEN | FOREGROUND_INTENSITY | BACKGROUND_GREEN | BACKGROUND_INTENSITY); 

                    cout << mapp[k][j]; 

                } 

                if (mapp[k][j] == '#') { 

                    SetConsoleTextAttribute(hStdOut, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_BLUE | BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_BLUE); 

                    cout << mapp[k][j]; 

                } 

                if (mapp[k][j] == '@') { 

                    SetConsoleTextAttribute(hStdOut, FOREGROUND_GREEN | FOREGROUND_RED); 

                     DWORD written;
                    WriteConsoleW(hStdOut, L"☺", 1, &written, nullptr);

                } 

                if (mapp[k][j] == '0') { 

                    SetConsoleTextAttribute(hStdOut, BACKGROUND_RED ); 

                    DWORD written;
                    WriteConsoleW(hStdOut, L"■", 2, &written, nullptr);

                } 

            } 

            position.Y++; 

            SetConsoleCursorPosition(hStdOut, position); 

        } 

        SetConsoleTextAttribute(hStdOut, BACKGROUND_BLUE | BACKGROUND_GREEN | BACKGROUND_RED ); 

        SetConsoleCursorPosition(hStdOut, { 20,20 }); 

        if (way_to_win != 0) 

            cout << "Box left: " << way_to_win; 

        SetConsoleTextAttribute(hStdOut, 15); 

    } 

    void restart(int& x, int& y,string m) { 

        x = 1, y = 2; 

        fileIn.open(m); 

        if (!fileIn.is_open()) 

            cout << "El problema!"; 

 

        for (int i = 0; i < 15; i++) 

            for (int f = 0; f < 47; f++) 

                fileIn >> mapp[i][f]; 

        fileIn.close(); 

        way_to_win = all_box; 

        draw_map(); 

        move(x, y,m); 

    } 

    void move(int& x, int& y, string m) { 

        _kbhit; 

        char c = _getch(); 

        if (c == KEY_ARROW_DOWN) { 

            if (mapp[x + 1][y] == '#'|| mapp[x + 1][y] == '*') 

                return; 

            if (mapp[x + 1][y] == '0') { 

                if (mapp[x + 2][y] == '#' || mapp[x + 2][y] == '0') 

                    return; 

                if (mapp[x + 2][y] == '*') 

                    way_to_win--; 

                mapp[x + 2][y] = '0'; 

 

            } 

            mapp[x][y] = '.'; 

            mapp[++x][y] = '@'; 

 

        } 

        if (c == KEY_ARROW_UP) { 

            if (mapp[x - 1][y] == '#'|| mapp[x - 1][y] == '*') 

                return; 

            if (mapp[x - 1][y] == '0') { 

                if (mapp[x - 2][y] == '#' || mapp[x - 2][y] == '0') 

                    return; 

                if (mapp[x - 2][y] == '*') 

                    way_to_win--; 

                mapp[x - 2][y] = '0'; 

 

            } 

            mapp[x][y] = '.'; 

            mapp[--x][y] = '@'; 

 

        } 

        if (c == KEY_ARROW_LEFT) { 

            if (mapp[x][y - 1] == '#'|| (mapp[x][y - 1] == '*')) 

                return; 

            if (mapp[x][y - 1] == '0') { 

                if (mapp[x][y - 2] == '#' || mapp[x][y - 2] == '0') 

                    return; 

                if (mapp[x][y - 2] == '*') 

                    way_to_win--; 

                mapp[x][y - 2] = '0'; 

 

            } 

            mapp[x][y] = '.'; 

            mapp[x][--y] = '@'; 

 

        } 

        if (c == KEY_ARROW_RIGHT) { 

            if (mapp[x][y + 1] == '#'|| mapp[x][y + 1] == '*') 

                return; 

            if (mapp[x][y + 1] == '0') { 

                if (mapp[x][y + 2] == '#' || mapp[x][y + 2] == '0') 

                    return; 

                if (mapp[x][y + 2] == '*') 

                    way_to_win--; 

                mapp[x][y + 2] = '0'; 

 

            } 

            mapp[x][y] = '.'; 

            mapp[x][++y] = '@'; 

        } 

        if (c == KEY_ENTER) 

            restart(x, y,m); 

        if (c == KEY_ESC) { 

            main_menu(); 

            return; 

        } 

    } 

    bool Win(){ 

        if (way_to_win == 0) 

            return true; 

        else 

            return false; 

    } 

}; 

 

class Game { 

    int x, y; 

    Logic* map; 

    int level; 

    string lvls[3]; 

public: 

    Game() { 

        x = 1; 

        y = 2; 

        lvls[0] = "map1.txt";  

        lvls[1] = "map2.txt"; 

        lvls[2] = "map3.txt"; 

         

    } 

    ~Game() { 

        delete map; 

    } 

    void draw_rules() { 

        string* rules = new string[10]; 

        ifstream fileIn; 

        fileIn.open("minirules.txt"); 

        if (!fileIn.is_open()) 

            cout << "El problema!"; 

        for (int i = 0; i < 10; i++) 

            getline(fileIn, rules[i]); 

        fileIn.close(); 

        COORD position = { 60,2 }; 

        SetConsoleCursorPosition(hStdOut, position); 

        SetConsoleTextAttribute(hStdOut, BACKGROUND_BLUE | BACKGROUND_GREEN | BACKGROUND_RED); 

        for (int j = 0; j < 10; j++) { 

            cout << rules[j]; 

            position.Y++; 

            SetConsoleCursorPosition(hStdOut, position); 

        } 

        SetConsoleTextAttribute(hStdOut, 15); 

        delete[] rules; 

    }; 

    void draw_win() { 

        string* win = new string[43]; 

        ifstream fileIn; 

        fileIn.open("win.txt"); 

        if (!fileIn.is_open()) 

            cout << "El problema!"; 

        for (int i = 0; i < 43; i++) 

            getline(fileIn, win[i]); 

        fileIn.close(); 

        COORD position = { 35,1 }; 

        SetConsoleCursorPosition(hStdOut, position); 

        SetConsoleTextAttribute(hStdOut, FOREGROUND_INTENSITY | FOREGROUND_GREEN); 

        for (int j = 0; j < 43; j++) { 

            cout << win[j]; 

            position.Y++; 

            SetConsoleCursorPosition(hStdOut, position); 

        } 

        delete[] win; 

    }; 

    void start(int lvl) { 

        level = lvl; 

        system("cls"); 

         

        if (level == 1) 

            map = new Logic(lvls[0], 4); 

        if(level == 2) 

            map = new Logic(lvls[1], 6); 

        if (level == 3) 

            map = new Logic(lvls[2], 8); 

        if (level > 3) { 

            system("cls"); 

            cout << "SORRY NOT LEVEL,BYE BYE"; 

            exit(0); 

            return; 

        } 

        font(600, 25, 25); 

        draw_rules(); 

        map->restart(x, y, lvls[level - 1]); 

        while (1) { 

            map->draw_map(); 

            draw_rules(); 

            map->move(x, y,lvls[level - 1]); 

            if (map->Win()) { 

                system("cls"); 

                draw_win(); 

                SetConsoleTextAttribute(hStdOut, FOREGROUND_RED); 

                SetConsoleCursorPosition(hStdOut, { 47,31 }); 

                system("pause"); 

                level++; 

                break; 

            } 

        } 

        start(level); 

    } 

}; 

 

class MENU{ 

private: 

    string m[MENU_LEN] ; 

    string l[MENU_LEN] ; 

    int level; 

public: 

    MENU() { 

        m[0] = "START"; m[1] = "LEVEL"; m[2] = "RULES"; m[3] = "LEAVE"; 

        l[0] = "1"; l[1] = "2"; l[2] = "3"; l[3] = "BACK"; 

        level = 1; 

        font(400, 7, 16); 

    } 

 

 

void draw_main_menu( COORD c, int k, int n, int len) { 

    SetConsoleTextAttribute(hStdOut, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_BLUE); 

    COORD cc = c; 

    for (int i = 0; i < n; i++) { 

        cc.Y = c.Y + i * len; 

        SetConsoleCursorPosition(hStdOut, cc); 

        cout << m[i]; 

    } 

    cc.Y = c.Y + k * len; 

    SetConsoleTextAttribute(hStdOut, FOREGROUND_RED); 

    SetConsoleCursorPosition(hStdOut, cc); 

    cout << m[k]; 

} 

 

void draw_level_menu(COORD c, int k, int n, int len) { 

    SetConsoleTextAttribute(hStdOut, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_BLUE); 

    COORD cc = c; 

    for (int i = 0; i < n; i++) { 

        cc.Y = c.Y + i * len; 

        SetConsoleCursorPosition(hStdOut, cc); 

        cout << l[i]; 

    } 

    cc.Y = c.Y + k * len; 

    SetConsoleTextAttribute(hStdOut, FOREGROUND_RED); 

    SetConsoleCursorPosition(hStdOut, cc); 

    cout << l[k]; 

} 

 

void anim() { 

    string** animationsokoban = new string * [15]; 

    for (int i = 0; i < 15; i++) 

        animationsokoban[i] = new std::string[36]; 

    ifstream fileIn; 

    fileIn.open("sokosk.txt"); 

    if (!fileIn.is_open()) 

        cout << "El problema!"; 

 

    for (int i = 0; i < 15; i++) 

        for (int j = 0; j < 36; j++) 

            getline(fileIn, animationsokoban[i][j]); 

 

    fileIn.close(); 

    COORD position = { 26,6 }; 

    COORD copyposition = position; 

    SetConsoleTextAttribute(hStdOut, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_BLUE); 

    for (int i = 0; i < 15; i++) { 

        SetConsoleCursorPosition(hStdOut, position); 

        copyposition = position; 

        if (i != 0) 

            Sleep(500); 

        for (int j = 0; j < 36; j++) { 

            cout << animationsokoban[i][j]; 

            copyposition.Y++; 

            SetConsoleCursorPosition(hStdOut, copyposition); 

        } 

    } 

    for (int i = 0; i < 15; i++) 

        delete[] animationsokoban[i];     

    delete[] animationsokoban; 

} 

 

void draw_logo() { 

    string* logo = new string[25]; 

    ifstream fileIn; 

    fileIn.open("logo.txt"); 

    if (!fileIn.is_open()) 

        cout << "El problema!"; 

    for (int i = 0; i < 25; i++) 

        getline(fileIn, logo[i]); 

    fileIn.close(); 

    COORD position = { 26,5 }; 

   

    SetConsoleTextAttribute(hStdOut, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_BLUE); 

    for (int j = 0; j < 25; j++) { 

        cout << logo[j]; 

        position.Y++; 

        SetConsoleCursorPosition(hStdOut, position); 

    } 

    delete[] logo; 

} 

 

void Rule() { 

    system("cls"); 

    draw_frame(55, 5, 140, 33, FOREGROUND_RED); 

    draw_frame(2, 2, 207, 47, FOREGROUND_BLUE | FOREGROUND_RED | FOREGROUND_GREEN); 

    string* rule = new string[25]; 

    ifstream fileIn; 

    fileIn.open("rules.txt"); 

    if (!fileIn.is_open()) 

        cout << "El problema!"; 

    for (int i = 0; i < 25; i++) 

        getline(fileIn, rule[i]); 

    COORD position = { 68,6 }; 

 

    SetConsoleTextAttribute(hStdOut, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_BLUE); 

    for (int j = 0; j < 25; j++) { 

        cout << rule[j]; 

        position.Y++; 

        SetConsoleCursorPosition(hStdOut, position); 

    } 

    delete[] rule; 

    system("pause"); 

    system("cls"); 

    main_menu(); 

    return; 

} 

 

void Level() { 

    system("cls"); 

    COORD cc = { 183,9 }; 

    char c; 

    draw_logo(); 

    int CurrentPos = 0; 

    while (1) { 

        draw_level_menu(cc, CurrentPos, MENU_LEN, 10); 

        draw_frame(170, 5, 200, 44, FOREGROUND_RED); 

        draw_frame(2, 2, 207, 47, FOREGROUND_BLUE | FOREGROUND_RED | FOREGROUND_GREEN); 

 

        _kbhit(); 

 

        c = _getch(); 

        if (c == -32) 

            c = _getch(); 

 

        if (c == KEY_ARROW_UP) 

            CurrentPos -= 1; 

 

        if (c == KEY_ARROW_DOWN) 

            CurrentPos += 1; 

 

        if (CurrentPos < 0) 

            CurrentPos = MENU_LEN - 1; 

 

        if (CurrentPos >= MENU_LEN) 

            CurrentPos = 0; 

 

        if (c == KEY_ENTER) { 

 

            if (CurrentPos == 0) 

                level = 1; 

            if (CurrentPos == 1) 

                level = 2; 

            if (CurrentPos == 2) 

                level = 3; 

            if (CurrentPos == 3) { 

                break; 

            } 

            anim(); 

            Game start; 

            start.start(level); 

            return; 

             

        } 

    } 

    system("cls"); 

    main_menu(); 

    return; 

} 

}; 

 

void main_menu() { 

    system("cls"); 

    Game start; 

    MENU menu; 

    int CurrentPos = 0; 

    COORD cc = { 183,9 }; 

    char c; 

    menu.draw_logo(); 

    while (1) { 

        menu.draw_main_menu(cc, CurrentPos, MENU_LEN, 10); 

        draw_frame(170, 5, 200, 44, FOREGROUND_RED); 

        draw_frame(2, 2, 207, 47, FOREGROUND_BLUE | FOREGROUND_RED | FOREGROUND_GREEN); 

 

        _kbhit(); 

 

        c = _getch(); 

        if (c == -32) 

            c = _getch(); 

 

        if (c == KEY_ARROW_UP) 

            CurrentPos -= 1; 

 

        if (c == KEY_ARROW_DOWN) 

            CurrentPos += 1; 

 

        if (CurrentPos < 0) 

            CurrentPos = MENU_LEN - 1; 

 

        if (CurrentPos >= MENU_LEN) 

            CurrentPos = 0; 

 

        if (c == KEY_ENTER) { 

            if (CurrentPos == 0) { 

                menu.anim(); 

                 

                start.start(1); 

                return; 

            } 

            if (CurrentPos == 1) { 

                menu.Level(); 

                return; 

            } 

            if (CurrentPos == 2) { 

                menu.anim(); 

                menu.Rule(); 

                return; 

            } 

            if (CurrentPos == 3) { 

                menu.anim(); 

                system("cls"); 

                exit(0); 

            } 

 

        } 

    } 

} 

int main() { 

    SetConsoleOutputCP(437);
    SetConsoleCP(437);
    CONSOLE_CURSOR_INFO structCursorInfo; 

    GetConsoleCursorInfo(hStdOut, &structCursorInfo); 

    structCursorInfo.bVisible = FALSE; 

    SetConsoleCursorInfo(hStdOut, &structCursorInfo); 

    main_menu(); 

}