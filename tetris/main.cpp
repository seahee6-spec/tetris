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

//int x = 3;
//int y = 1;
int overlap_count = 0;
//int rotate = 0;
//int which_block = 0;
const int block_number_cpunting = 7;
char color_array[block_number_cpunting] = {4,9,2,5,6,3,8};
//int total_score = 0;
//int preview_block_num = 1;
//int overlap_check_for_ghost = 1;

//int prev_x = 0;
//int prev_rotate = 0;
//int prev_ghost_y = 0;

struct ghost_variable
{
    int prev_x = 0;
    int prev_rotate = 0;
    int prev_ghost_y = 0;
};

//struct ghost_variable ghost_var;
typedef struct
{
    int x;
    int y;
} position_x_y;

//position_x_y pos_x_y;

typedef struct
{
    int count;
    int rotate;
    int which_block;
    int total_score;
    int preview_block_num;
    int overlap_check_for_ghost;
} block_variable;

//block_variable block_var;

typedef struct
{
    struct ghost_variable ghost_var;
    position_x_y pos_x_y;
    block_variable block_var;
}global_variable;

global_variable global_var;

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
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,1,1,1,1,1,1,1,1,1,1,1 },
};

char background_value[22][12] =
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
    { 1,0,0,0,0,0,0,0,0,0,0,1 },
    { 1,1,1,1,1,1,1,1,1,1,1,1 },
};



//char block_L[4][4] =
//{
//    { 0,0,0,0 },
//    { 0,1,0,0 },
//    { 0,1,1,1 },
//    { 0,0,0,0 }
//};

//회전, 가로, 세로
//char block_L[4][4][4] =
//{ {
//    { 0,0,0,0 },
//    { 0,1,0,0 },
//    { 0,1,1,1 },
//    { 0,0,0,0 }
//},
//{
//    { 0,0,0,0 },
//    { 0,1,1,0 },
//    { 0,1,0,0 },
//    { 0,1,0,0 }
//},
//{
//    { 0,0,0,0 },
//    { 1,1,1,0 },
//    { 0,0,1,0 },
//    { 0,0,0,0 }
//}
//,{
//    { 0,0,1,0 },
//    { 0,0,1,0 },
//    { 0,1,1,0 },
//    { 0,0,0,0 }
//} };
//블락종류, 회전, 가로, 세로
char block[7][4][4][4] =
{
    { //1-ㄴ
        {
            { 0,0,0,0 },
            { 0,1,0,0 },
            { 0,1,1,1 },
            { 0,0,0,0 }
        },
        {
            { 0,0,0,0 },
            { 0,1,1,0 },
            { 0,1,0,0 },
            { 0,1,0,0 }
        },
        {
            { 0,0,0,0 },
            { 1,1,1,0 },
            { 0,0,1,0 },
            { 0,0,0,0 }
        }
        ,{
            { 0,0,1,0 },
            { 0,0,1,0 },
            { 0,1,1,0 },
            { 0,0,0,0 }
        }
    },
    { //2-ㅁ
        {
            { 0,0,0,0 },
            { 0,1,1,0 },
            { 0,1,1,0 },
            { 0,0,0,0 }
        },
        {
            { 0,0,0,0 },
            { 0,1,1,0 },
            { 0,1,1,0 },
            { 0,0,0,0 }
        },
        {
            { 0,0,0,0 },
            { 0,1,1,0 },
            { 0,1,1,0 },
            { 0,0,0,0 }
        }
        ,{
            { 0,0,0,0 },
            { 0,1,1,0 },
            { 0,1,1,0 },
            { 0,0,0,0 }
        }
    },
    { //3-ㅣ
        {
            { 0,0,1,0 },
            { 0,0,1,0 },
            { 0,0,1,0 },
            { 0,0,1,0 }
        },
        {
            { 0,0,0,0 },
            { 0,0,0,0 },
            { 1,1,1,1 },
            { 0,0,0,0 }
        },
        {
            { 0,1,0,0 },
            { 0,1,0,0 },
            { 0,1,0,0 },
            { 0,1,0,0 }
        }
        ,{
            { 0,0,0,0 },
            { 1,1,1,1 },
            { 0,0,0,0 },
            { 0,0,0,0 }
        }
    },
    { //4-ㅗ
        {
            { 0,0,0,0 },
            { 0,0,1,0 },
            { 0,1,1,1 },
            { 0,0,0,0 }
        },
        {
            { 0,0,0,0 },
            { 0,1,0,0 },
            { 0,1,1,0 },
            { 0,1,0,0 }
        },
        {
            { 0,0,0,0 },
            { 1,1,1,0 },
            { 0,1,0,0 },
            { 0,0,0,0 }
        }
        ,{
            { 0,0,1,0 },
            { 0,1,1,0 },
            { 0,0,1,0 },
            { 0,0,0,0 }
        }
    },
    { //5-ㄴ 반대
        {
            { 0,0,0,0 },
            { 0,0,0,1 },
            { 0,1,1,1 },
            { 0,0,0,0 }
        },
        {
            { 0,0,0,0 },
            { 0,1,0,0 },
            { 0,1,0,0 },
            { 0,1,1,0 }
        },
        {
            { 0,0,0,0 },
            { 1,1,1,0 },
            { 1,0,0,0 },
            { 0,0,0,0 }
        }
        ,{
            { 0,1,1,0 },
            { 0,0,1,0 },
            { 0,0,1,0 },
            { 0,0,0,0 }
        }
    },
    { //6-z
        {
            { 0,0,0,0 },
            { 0,0,1,1 },
            { 0,1,1,0 },
            { 0,0,0,0 }
        },
        {
            { 0,0,0,0 },
            { 0,1,0,0 },
            { 0,1,1,0 },
            { 0,0,1,0 }
        },
        {
            { 0,0,0,0 },
            { 0,1,1,0 },
            { 1,1,0,0 },
            { 0,0,0,0 }
        }
        ,{
            { 0,1,0,0 },
            { 0,1,1,0 },
            { 0,0,1,0 },
            { 0,0,0,0 }
        }
    },
        { //7-z 반대
        {
            { 0,0,0,0 },
            { 1,1,0,0 },
            { 0,1,1,0 },
            { 0,0,0,0 }
        },
        {
            { 0,0,1,0 },
            { 0,1,1,0 },
            { 0,1,0,0 },
            { 0,0,0,0 }
        },
        {
            { 0,0,0,0 },
            { 0,1,1,0 },
            { 0,0,1,1 },
            { 0,0,0,0 }
        }
        ,{
            { 0,0,0,0 },
            { 0,0,1,0 },
            { 0,1,1,0 },
            { 0,1,0,0 }
        }
        }

};



void make_background()
{
    for (int j = 0; j < 22; j++)
    {

        for (int i = 0; i < 12; i++)
        {
            if (background[j][i] >= 1)
            {
                if (i > 0 && i < 11 && j>0 && j < 21)
                        {
                            setcolor(background[j][i], 0);
                            gotoxy(i, j);
                            printf("*");
                        }
            //    if (i > 0 && i < 11 && j>0 && j < 21 && background[j][i] == 1)
            //    {
            //        setcolor(4, 0);
            //        gotoxy(i, j);
            //        printf("*");
            //    }
            //    else if (i > 0 && i < 11 && j>0 && j < 21 && background[j][i] == 2)
            //    {
            //        setcolor(9, 0);
            //        gotoxy(i, j);
            //        printf("*");
            //    }
            //    else if (i > 0 && i < 11 && j>0 && j < 21 && background[j][i] == 3)
            //    {
            //        setcolor(2, 0);
            //        gotoxy(i, j);
            //        printf("*");
            //    }
            //    else if (i > 0 && i < 11 && j>0 && j < 21 && background[j][i] == 4)
            //    {
            //        setcolor(6, 0);
            //        gotoxy(i, j);
            //        printf("*");
            //    }
            //    else if (i > 0 && i < 11 && j>0 && j < 21 && background[j][i] == 5)
            //    {
            //        setcolor(13, 0);
            //        gotoxy(i, j);
            //        printf("*");
            //    }
            //    else if (i > 0 && i < 11 && j>0 && j < 21 && background[j][i] == 6)
            //    {
            //        setcolor(14, 0);
            //        gotoxy(i, j);
            //        printf("*");
            //    }
            //    else if (i > 0 && i < 11 && j>0 && j < 21 && background[j][i] == 7)
            //    {
            //        setcolor(11, 0);
            //        gotoxy(i, j);
            //        printf("*");
            //    }
                else
                {
                    setcolor(7, 0);
                    gotoxy(i, j);
                    printf("*");
                }
            }
            else if (background[j][i] == 0)
            {
                setcolor(7, 0);
                gotoxy(i, j);
                printf("-");
            }
        }
    }
}

void make_background_value()
{
    for (int j = 0; j < 22; j++)
    {
        for (int i = 0; i < 12; i++)
        {
            if (background[j][i] >= 1)
            {
                if (i > 0 && i < 11 && j>0 && j < 21)
                {
                    setcolor(background[j][i], 0);
                    gotoxy(i + 15, j);
                    printf("%d", background[j][i]);
                }
                else
                {
                    setcolor(7, 0);
                    gotoxy(i + 15, j);
                    printf("1");
                }
            }
                //if (i > 0 && i < 11 && j>0 && j < 21 && background[j][i] == 1)
                //{
                //    setcolor(4, 0);
                //    gotoxy(i + 15, j);
                //    printf("1");
                //}
                //else if (i > 0 && i < 11 && j>0 && j < 21 && background[j][i] == 2)
                //{
                //    setcolor(9, 0);
                //    gotoxy(i + 15, j);
                //    printf("1");
                //}
                //else if (i > 0 && i < 11 && j>0 && j < 21 && background[j][i] == 3)
                //{
                //    setcolor(2, 0);
                //    gotoxy(i + 15, j);
                //    printf("1");
                //}
                //else if (i > 0 && i < 11 && j>0 && j < 21 && background[j][i] == 4)
                //{
                //    setcolor(6, 0);
                //    gotoxy(i + 15, j);
                //    printf("1");
                //}
                //else if (i > 0 && i < 11 && j>0 && j < 21 && background[j][i] == 5)
                //{
                //    setcolor(13, 0);
                //    gotoxy(i + 15, j);
                //    printf("1");
                //}
                //else if (i > 0 && i < 11 && j>0 && j < 21 && background[j][i] == 6)
                //{
                //    setcolor(14, 0);
                //    gotoxy(i + 15, j);
                //    printf("1");
                //}
                //else if (i > 0 && i < 11 && j>0 && j < 21 && background[j][i] == 7)
                //{
                //    setcolor(11, 0);
                //    gotoxy(i + 15, j);
                //    printf("1");
                //}
                //else
                //{
                //    setcolor(7, 0);
                //    gotoxy(i + 15, j);
                //    printf("1");
                //}
            else
            {
                setcolor(7, 0);
                gotoxy(i + 15, j);
                printf("0");
            }
        }
    }
}

void make_block(int x, int y)
{
    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {

            if (block[global_var.block_var.which_block][global_var.block_var.rotate][j][i] == 1)
            {
                gotoxy(i + x, j + y);
                setcolor(color_array[global_var.block_var.which_block],0);
                printf("*");
            }
        }
    }
}

            //else if (which_block == 1)
            //{

            //    if (block[which_block][rotate][j][i] == 1)
            //    {
            //        gotoxy(i + x, j + y);
            //        setcolor(9, 0);
            //        printf("*");
            //    }
            //}

            //else if (which_block == 2)
            //{

            //    if (block[which_block][rotate][j][i] == 1)
            //    {
            //        gotoxy(i + x, j + y);
            //        setcolor(2, 0);
            //        printf("*");
            //    }
            //}
            //else if (which_block == 3)
            //{

            //    if (block[which_block][rotate][j][i] == 1)
            //    {
            //        gotoxy(i + x, j + y);
            //        setcolor(6, 0);
            //        printf("*");
            //    }
            //}
            //else if (which_block == 4)
            //{

            //    if (block[which_block][rotate][j][i] == 1)
            //    {
            //        gotoxy(i + x, j + y);
            //        setcolor(13, 0);
            //        printf("*");
            //    }
            //}
            //else if (which_block == 5)
            //{

            //    if (block[which_block][rotate][j][i] == 1)
            //    {
            //        gotoxy(i + x, j + y);
            //        setcolor(14, 0);
            //        printf("*");
            //    }
            //}
            //else if (which_block == 6)
            //{

            //    if (block[which_block][rotate][j][i] == 1)
            //    {
            //        gotoxy(i + x, j + y);
            //        setcolor(11, 0);
            //        printf("*");
            //    }
            //}

            //else if (block[which_block][rotate][j][i] == 0)
            //{
            //    gotoxy(i+x, j+y);
            //    printf("-");
            //}
//        }
//    }
//}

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

void make_ghost_block(int x, int y) // x, y : 백그라운드에서 블락 제일 왼쪽/위를 가리키는 위치 값
{
    global_var.ghost_var.prev_ghost_y = y;

    for (int j = 0; j < 4; j++) // j : 가로줄 출력
    {
        for (int i = 0; i < 4; i++) // i : 세로줄 출력
        {
            if (block[global_var.block_var.which_block][global_var.block_var.rotate][j][i] == 1)
            {
                gotoxy(i + x, j + y);
                setcolor(14, 0);  // red color
                printf("*");
            }

        }
    }
}

void delete_ghost_block(int x, int y)
{
    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block[global_var.block_var.which_block][global_var.ghost_var.prev_rotate][j][i] == 1)
            {
                if (background[j + y][i + x] == 0)
                {
                    gotoxy(i + x, j + y);
                    setcolor(7, 0);  // 7 : gray color
                    printf("-");
                }
            }
        }
    }
}


void delete_block(int x, int y)
{
    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block[global_var.block_var.which_block][global_var.block_var.rotate][j][i] == 1 && background[j + y][i + x] != 1)
            {
                gotoxy(i + x, j + y);
                setcolor(7, 0);
                printf("-");
            }
        }
    }
}

            //else if (block[which_block][rotate][j][i] == 0)
            //{
            //    gotoxy(i+x, j+y);
            //    printf("-");
            //}
//        }
//    }
//}

int overlap_check(int x, int y)
{
    int overlap_count = 0;

    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block[global_var.block_var.which_block][global_var.block_var.rotate][j][i] == 1 && (background[j + y][i + x] >= 1 ))
            {
                overlap_count++;

                //gotoxy(i + x, j + y);
                //setcolor(9, 0); // 9 : 밝은 blue
                //printf("*");
            }
        }
    }

    //gotoxy(1, 25);
    //printf("overlap_count = %d ", overlap_count);

    return overlap_count;
}

int overlap_check_rotate(int x, int y)
{
    int overlap_count = 0;
    int rotate_temp = global_var.block_var.rotate;

    rotate_temp++;
    if (rotate_temp == 4)
    {
        rotate_temp = 0;
    }

    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block[global_var.block_var.which_block][rotate_temp][j][i] == 1 && background[j + y][i + x] >= 1)
            {
                overlap_count++;

                //gotoxy(i + x, j + y);
                //setcolor(9, 0); // 9 : 밝은 blue
                //printf("*");
            }
        }
    }

    //gotoxy(1, 25);
    //printf("overlap_count = %d ", overlap_count);

    return overlap_count;
}
//블락값 1을 백그라운드 배열에 추가
void insert_block(int x, int y)
{
    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block[global_var.block_var.which_block][global_var.block_var.rotate][j][i] == 1)
            {
                background[j + y][i + x] = color_array[global_var.block_var.which_block];
                //if (which_block == 0)
                //{
                //    background[j + y][i + x] = 1;
                //}
                //else if (which_block == 1)
                //{
                //    background[j + y][i + x] = 2;
                //}
                //else if (which_block == 2)
                //{
                //    background[j + y][i + x] = 3;
                //}
                //else if (which_block == 3)
                //{
                //    background[j + y][i + x] = 4;
                //}
                //else if (which_block == 4)
                //{
                //    background[j + y][i + x] = 5;
                //}
                //else if (which_block == 5)
                //{
                //    background[j + y][i + x] = 6;
                //}
                //else if (which_block == 6)
                //{
                //    background[j + y][i + x] = 7;
                //}
                background_value[j + y][i + x] = 1;
            }
        }
    }
}

void caculate_score(int score)
{

    gotoxy(0, 25);
    printf("Total Score =%d", score);

}

void preview_block()
{
    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {

            if (block[global_var.block_var.preview_block_num][global_var.block_var.rotate][j][i] == 1)
            {
                gotoxy( i + 30, j + 0);
                setcolor(color_array[global_var.block_var.preview_block_num], 0);
                printf("*");
            }
            else
            {
                gotoxy(i + 30, j + 0);
                setcolor(7, 0);
                printf("-");
            }
        }
    }
}
void line_check(int line_num)
{
    int block_number_in_line = 0;
    for (int i = 0; i < 10; i++)
    {

        if (background_value[line_num][i + 1] == 1)
        {
            block_number_in_line++;
        }
    }
    if (block_number_in_line == 10)
    {
        for (int j = line_num; j > 1; j--)
        {
            for (int i = 0; i < 10; i++)
            {
                background_value[j][i + 1] = background_value[j - 1][i + 1];
                background[j][i + 1] = background[j - 1][i + 1];
            }
        }
        make_background();
        make_background_value();
        //--------------------------
        //점수 계산
        global_var.block_var.total_score += 10;
        caculate_score(global_var.block_var.total_score);
    }
}
char temp_background_line[10] = { 1,1,0,1,1,1,0,1,1,0 };

void insert_line()
{
    for (int j = 1; j < 20; j++)
    {
        for (int i = 0; i < 10; i++)
        {
            background[j][i] = background[j+1][i];
            background_value[j][i] = background_value[j + 1][i];
        }
    }

    for (int i = 0; i < 10; i++)
    {
        background[20][i] = temp_background_line[i];
        background_value[20][i] = temp_background_line[i];
    }
    make_background();
    make_background_value();
     
}


int find_y_for_ghost_block(int x, int y)
{
    int overlap_check_for_ghost = 1;

    while (1)
    {
        int overlap_count = overlap_check(global_var.pos_x_y.x, global_var.pos_x_y.y + overlap_check_for_ghost); // 임시로 아래쪽(y+1)을 overlap 이 있는지 체크한다.
        if (overlap_count == 0) // 아래쪽이 overlap 이 없을 때 블락을 지우고 그린다.
        {
            overlap_check_for_ghost++;
        }
        else
        {
            overlap_check_for_ghost--;

            break;
        }
    }

    return overlap_check_for_ghost;
}

void ghost_block(int x, int yock)
{
    delete_ghost_block(global_var.ghost_var.prev_x, global_var.ghost_var.prev_ghost_y);
    int overlap_check_for_ghost_after = find_y_for_ghost_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
    make_ghost_block(global_var.pos_x_y.x, global_var.pos_x_y.y + overlap_check_for_ghost_after);
}

void init_func()
{
    global_var.pos_x_y.x = 3;
    global_var.pos_x_y.y = 1;

    global_var.block_var.count = 0;
    global_var.block_var.rotate = 0;
    global_var.block_var.which_block = 0;
    global_var.block_var.total_score = 0;
    global_var.block_var.preview_block_num = 1;
    global_var.block_var.overlap_check_for_ghost = 1;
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

    
    init_func();
    make_background();
    make_background_value();
    caculate_score(global_var.block_var.total_score);
    preview_block();
    //int count = 0;
    while (1)
    {
        if (_kbhit())
        {

            char key = _getch();

            if (key == 'a')
            {
                int overlap_count = overlap_check(global_var.pos_x_y.x - 1, global_var.pos_x_y.y); // 임시로 아래쪽(y+1)을 overlap 이 있는지 체크한다.
                if (overlap_count == 0) // 아래쪽이 overlap 이 없을 때 블락을 지우고 그린다.
                {
                    delete_block(global_var.pos_x_y.x - 1, global_var.pos_x_y.y);
                    global_var.pos_x_y.x--;
                    make_background();
                    make_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                    ghost_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                }
            }
            else if (key == 'd')
            {
                int overlap_count = overlap_check(global_var.pos_x_y.x + 1, global_var.pos_x_y.y); // 임시로 아래쪽(y+1)을 overlap 이 있는지 체크한다.
                if (overlap_count == 0) // 아래쪽이 overlap 이 없을 때 블락을 지우고 그린다.
                {
                    delete_block(global_var.pos_x_y.x + 1, global_var.pos_x_y.y);
                    global_var.pos_x_y.x++;
                    make_background();
                    make_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                    ghost_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                }
            }
            else if (key == 's')
            {
                int overlap_count = overlap_check(global_var.pos_x_y.x, global_var.pos_x_y.y + 1); // 임시로 아래쪽(y+1)을 overlap 이 있는지 체크한다.
                if (overlap_count == 0) // 아래쪽이 overlap 이 없을 때 블락을 지우고 그린다.
                {
                    delete_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                    global_var.pos_x_y.y++;
                    make_background();
                    make_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                    ghost_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                }
            }
            else if (key == 'w')
            {
                //int overlap_count = overlap_check(x, y + 1); // 임시로 아래쪽(y+1)을 overlap 이 있는지 체크한다.
                //if (overlap_count == 0) // 아래쪽이 overlap 이 없을 때 블락을 지우고 그린다.
                //{
                //    delete_block(x, y);
                //    y++;
                //    make_block(x, y);
                //}
            }
            else if (key == ' ')
            {
                while (1)
                {
                    int overlap_count = overlap_check(global_var.pos_x_y.x, global_var.pos_x_y.y + 1); // 임시로 아래쪽(y+1)을 overlap 이 있는지 체크한다.
                    if (overlap_count == 0) // 아래쪽이 overlap 이 없을 때 블락을 지우고 그린다.
                    {
                        delete_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                        make_background();
                        global_var.pos_x_y.y++;
                        //ghost_block();
                        make_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                    }
                    else
                    {
                        break;
                    }
                    Sleep(10);
                }
            }
            else if (key == 'r')
            {

                int overlap_count = overlap_check_rotate(global_var.pos_x_y.x, global_var.pos_x_y.y - 1); // 임시로 아래쪽(y+1)을 overlap 이 있는지 체크한다.
                if (overlap_count == 0) // 아래쪽이 overlap 이 없을 때 블락을 지우고 그린다.
                {
                    delete_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                    global_var.block_var.rotate++;
                    if (global_var.block_var.rotate == 4)
                    {
                        global_var.block_var.rotate = 0;
                    }
                    make_background();
                    make_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                    ghost_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                }
            }
            else if (key == 'i')
            {
                insert_line();
            }

        }

        if (global_var.block_var.count == 30) // 10 ms * 100 = 1000 ms(1 SEC)
        {
            global_var.block_var.count = 0;
            //-----------------
            int overlap_count = overlap_check(global_var.pos_x_y.x, global_var.pos_x_y.y + 1); // 임시로 아래쪽(y+1)을 overlap 이 있는지 체크한다.
            if (overlap_count == 0) // 아래쪽이 overlap 이 없을 때 블락을 지우고 그린다.
            {
                delete_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                global_var.pos_x_y.y++;
                make_background();
                make_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                ghost_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
            }
            else // 블락이 바닥에 닿았을 때 블락을 새로 내린다.
            {
                insert_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                make_background_value();
                global_var.block_var.preview_block_num++;
                if (global_var.block_var.preview_block_num == 7)
                {
                    global_var.block_var.preview_block_num = 0;
                }
                preview_block();


                for (int i = 1; i < 21; i++)
                {
                    line_check(i);
                }

                global_var.pos_x_y.x = 3;
                global_var.pos_x_y.y = 1;
                global_var.block_var.rotate = 0;
                global_var.block_var.which_block++;
                if (global_var.block_var.which_block == block_number_cpunting)
                {
                    global_var.block_var.which_block = 0;
                }
                make_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                ghost_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
            }
            //-----------------

        }

        global_var.block_var.count++;
        Sleep(10);

    }
    gotoxy(1, 25);
    printf("overlap_count = %d", overlap_count);

    //return overlap_count;
}