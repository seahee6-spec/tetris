#include<stdio.h>
#include <windows.h> // API 사용을 위한 헤더
#include <conio.h>

void gotoxy(int x, int y) {
    COORD Pos; // 커서의 좌표를 저장하는 구조체
    Pos.X = x;
    Pos.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), Pos);
}

void setcolor(int text_color, int bg_color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), text_color + (bg_color << 4));
}

//void function(int a, int b)
//{
//    printf("haha = %d, %d \n", a, b);
//}

char background[22][12] =
{
    { 1,1,1,1,1,1,1,1,1,1,1,1 },
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,0,0,0,0,1,0,0,0,0,0,1 },
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,1,1,1,1,1,1,1,1,1,1,1 },
};

char block_L[4][4] =
{
    { 0,0,0,0 },
    { 0,1,0,0 },
    { 0,1,1,1 },
    { 0,0,0,0 }
};

void make_background()
{
    for (int j = 0; j < 22; j++)
    {

        for (int i = 0; i < 12; i++)
        {
            if (background[j][i] == 1)
            {
                gotoxy(i, j);
                printf("*");
            }
            else if (background[j][i] == 0)
            {
                gotoxy(i, j);
                printf("-");
            }
        }
    }
}

//void make_background2()
//{
//    for (int j = 1; j < 21; j++)
//    {
//
//        for (int i = 1; i < 11; i++)
//        {
//            if (background[j][i] == 1)
//            {
//                gotoxy(i, j);
//                setcolor(9, 0);
//                printf("*");
//            }
//        }
//    }
//}


void make_block(int x, int y)
{
    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block_L[j][i] == 1)
            {
                gotoxy(i+x, j+y);
                setcolor(4, 0);
                printf("*");
            }

            //else if (block_L[j][i] == 0)
            //{
            //    gotoxy(i+x, j+y);
            //    printf("-");
            //}
        }
     }
}

//void func()
//gotoxy(0, 0);
//printf("*");
//
//Sleep(300);
//printf("*");
//
//Sleep(300);
//printf("*");
//
//Sleep(300);
//printf("*");
//
//Sleep(300);
//printf("*");
//
//--------------------------------------------
//for (int i = 0; i < 5; i++)
//{
//    Sleep(300);
//    printf("\b \b");
//}
//for (int j = 0; j < 5; j++)
//{
//    for (int i = 0; i < 2 && i < j + 1; i++)
//    {
//        Sleep(300);
//        printf("\b");
//    }
//    printf(" ");
//}
//for (int i = 0; i < 5; i++)
//{
//    gotoxy(i, 0);
//    printf("*");
//    Sleep(300);
//}
//for (int i = 0; i < 5; i++)
//{
//    gotoxy(4 - i, 0);
//    printf(" ");
//    Sleep(300);
//}

void delete_block(int x, int y)
{
    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block_L[j][i] == 1 && background[j + y][i + x] != 1)
            {
                gotoxy(i+x, j+y);
                setcolor(7, 0);
                printf("-");
            }

            //else if (block_L[j][i] == 0)
            //{
            //    gotoxy(i+x, j+y);
            //    printf("-");
            //}
        }
    }
}
int x = 3;
int y = 1;
int overlap_count = 0;
void overlap_check(int x, int y)
{

    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block_L[j][i] == 1 && background[j + y][i + x] == 1)
            {
                overlap_count++;
                setcolor(9, 0);
                gotoxy(i + x, j + y);
                printf("*");
            }
            if (block_L[j][i] == 1 && background[j + y-1][i + x-1] == 1)
            {
                setcolor(7, 0);
                gotoxy(i + x-1, j + y-1);
                printf("*");
            }

        }
    }

    gotoxy(1, 25);
    printf("overlapcheck=%d", overlap_count);
}



void main()
{
    // -----------------------
    //func();
    // -----------------------
    //for (int i = 0; i < 10; i++)
    //{
        //make_block(0, i);
    //    Sleep(1000);
    //    delete_block(0, i);
    //make_block(x, y);
    //}

    make_background();
    int count = 0;
    while (1)
    {
        if (_kbhit())
        {

            char key = _getch();

            if (key == 'a' && x>0)
            {
                delete_block(x, y);
                x--;
                make_block(x, y);
                overlap_check(x, y);
            }
            else if (key == 'd' && x<8)
            {
                delete_block(x, y);
                x++;
                make_block(x, y);
                overlap_check(x, y);
            }
            else if (key == 's' && y<18)
            {
                delete_block(x, y);
                y++;
                make_block(x, y);
                overlap_check(x, y);
            }
            else if (key == 'w' && y>0)
            {
                delete_block(x, y);
                y--;
                make_block(x, y);
                overlap_check(x, y);
            }

        
        }
        
        if (count == 100)
        {
            count = 0;



            if (y < 18)
            {
                delete_block(x, y);
                y++;
                make_block(x, y);
                overlap_check(x, y);
            }

           // make_background2();
        }
        
        count++;
        Sleep(10);
        
    }
    gotoxy(1, 25);
    printf("overlap_count = %d", overlap_count);
    
}