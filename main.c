#define _CRT_SECURE_NO_WARNINGS
#include"main.h"
int main()
{//遇到最大的问题是如果玩家输入了非整型的数据，就会循环卡死，用getchar解决了
	srand((unsigned int)time(NULL));
	int input,c = 0;
	do
	{
		menu();
		scanf("%d",&input);
		while ((c = getchar()) != '\n' && c != EOF);
		if (input == 1) 
		{
			printf("开始游戏\n");
			game();
		}
		if (input == 0)
		{
			printf("已退出游戏\n");
			return 0;
		}
		else
			printf("输入错误，请从新输入1或0\n");
	} while (input);
}

