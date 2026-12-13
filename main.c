#define _CRT_SECURE_NO_WARNINGS
#include"main.h"
int main()
{
	srand((unsigned int)time(NULL));
	x:
	menu();
	int input = 0;
	int z = scanf("%d", &input);
	if (z != 1)
	{
		while (getchar() != '\n');
		{
			printf("输入错误，请输入0或1\n");
			goto x;
		}
	}
	while (input)
	{
		if (input == 1)
		{
			game();
			break;
		}
		if (input == 0)
		{
			printf("已退出游戏\n");
			return 0;
		}
		else
		{
			printf("输入错误，请输入1或0\n");
			scanf("%d", &input);
		}
	}
}
