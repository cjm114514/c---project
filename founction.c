#define _CRT_SECURE_NO_WARNINGS
#include"main.h"
void menu()
{
	printf("-------------------\n");
	printf("-------1.play------\n");
	printf("-------0.exit------\n");
	printf("-------------------\n");
}
void build(char board[ROWS][COLS],int r,int c)
{
	int x = 0;
	int y = 0;
	for (x = 1;x <= r;x++)
	{
		for (y = 1;y <= c;y++)
			printf("%c ",board[x][y]);
		printf("\n");
	}
	printf("\n");
}
//初始化棋盘
void init_board(char board[ROWS][COLS], int r,int c,char z)
{
	int x = 0;
	int y = 0;
	for (x = 0;x < r;x++)
	{
		for (y = 0;y < c;y++)
			board[x][y] = z;
	}
}
//布置地雷
void set_mine(char board[ROWS][COLS], int r, int c)
{
	int mines = 10;
	while (mines)
	{
		int x = rand() % r + 1;
		int y = rand() % c + 1;
		if (board[x][y] == '0')
		{
			board[x][y] = '1';
			mines--;
		}
	}
} 
int number(char board[ROWS][COLS], int x, int y)
{
	int number = 0;
	for (int i = x -1;i <= x + 1;i++)
	{
		for (int j = y - 1;j <= y + 1;j++)
		{
			if (board[i][j] == '1')//这里犯迷糊了，最开始写的board[x][y] == '1'，我说怎么会一直算不出来排查点的雷数
				number++;
		}
	}
	return number;
}
void judge(char board1[ROWS][COLS], char board2[ROWS][COLS], int x, int y)//判断玩家输入的坐标是不是有地雷,并且在不是雷的情况下显示周围有几个雷
{                //mine                 //show 
	int win = 0;
	while (win < ROW * COL - 10)
	{
		printf("请输入坐标：\n");
		scanf("%d%d", &x, &y);
		if (x < 1 || x > ROW || y < 1 || y > COL)
		{
			printf("坐标非法，请重新输入\n");
			continue;
		}
		if(board1[x][y] == '1') 
		{                       
			printf("很遗憾，被炸死了，游戏失败\n");
			build(board1, ROW, COL);
			break;
		}
		if (board2[x][y] != '*') 
		{
			printf("该坐标已排查过，请重新输入坐标吧\n");
			continue;
		}                                  
		else
		{
			board2[x][y] = number(board1, x, y) + '0';//这里要写如果玩家点的位置没有雷，就在这个坐标处显示周围八个格子里面有几个雷
			build(board2, ROW, COL);                               //这里用赋值的方式来替换该坐标的字符
			win++;          //这里有bug，当我输入坐标之后不会打印改变后字符，而是继续打印9*9的*                         
		}                   //已修好，这里是因为前面board[][]中应该设置ROWS和COLS，不然设置ROW和COL会导致地址对不上
		if (win == ROW * COL - 10)//服了，这里少打了一个等号，变成赋值了，导致一输入坐标就显示成功，气死我了，害我查了好久
		{
			printf("恭喜通关！\n");
			build(board1, ROW, COL);
		}
	}
}
void game()
{
	char mine[ROWS][COLS];//设置了棋盘
	char show[ROWS][COLS];

	init_board(mine, ROWS, COLS, '0');//'0'表示没有地雷,'1'表示有地雷
	init_board(show, ROWS, COLS, '*');
	set_mine(mine, ROW, COL);//在mine里面布置地雷
	build(show,ROW,COL);
	//build(mine, ROW, COL);
	judge(mine, show,ROW,COL);
}

//还可以改进的点：
//1，输入的x坐标和y坐标是反着的，如：输入2，1，显示的是第二行，第一列的情况
//2，游戏中可以加入表格的横纵坐标，从1到9
//3，游戏结束之后可以加入一个“再玩一遍”的选项
//4，游戏可以加入计时功能，结束之后显示花了多久
//5，游戏中可以加入点开一片的功能，现在还写不出来