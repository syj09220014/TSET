#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<conio.h>
//判断
int Judge(int Map[8][8]) 
{
	for (int i = 0; i < 8; i++)
	{
		//如果地图存在普通箱子,则通过失败
		for (int j = 0; j < 8; j++)
		{
			if (Map[i][j] == 3) {
				return 0;//通过失败
			}
			
		}
	}
	return 1;
}

	

int main()
{

	//0是空地，1是墙，2是目的地，3是箱子，4是人物
	int Map[8][8] =
	{
		0,0,1,1,1,0,0,0,
		0,0,1,2,1,0,0,0,
		1,1,1,0,1,1,1,1,
		1,1,1,3,0,3,2,1,
		1,2,0,3,4,0,1,1,
		1,1,1,1,3,1,0,0,
		0,0,0,1,2,1,0,0,
		0,0,0,1,1,1,0,0,
	};
	while (1)
	{
		system("cls");
		for (int i = 0; i < 8; i++)
		{
			for (int j = 0; j < 8; j++)
			{
				switch (Map[i][j])
				{
					case 0:printf(" "); break;//空地
					case 1:printf("■"); break;//墙
					case 2:printf("●"); break;//目的地
					case 3:printf("★"); break;//箱子
					case 4:printf("♀"); break;//人
					case 5:printf("★"); break;
					case 6:printf("♀"); break;
				}

			}
			printf("\n");
		}
		if (Judge(Map))
		{
			printf("通过成功");
			return 0;
		};
		//2.人物移动
		//2.1人物定位
		int xPos = 0, yPos = 0;
		for (int i = 0; i < 8; i++) {
			for (int j = 0; j < 8; j++) {
				if (Map[i][j] == 4) {
					yPos = i;//行
					xPos = j;//列
				}
			}
		}
		printf("(%d,%d)\n", yPos, xPos);
		//2.2人物的移动
		switch (_getch()) {
		case'w':
			if (Map[yPos - 1][xPos] == 0 || Map[yPos - 1][xPos] == 2)
			{
				Map[yPos - 1][xPos] += 4;//人物向上
				Map[yPos][xPos] -= 4;//人物原来位置的图案转换
			}
			//如果有箱子
			else if (Map[yPos - 1][xPos] == 3)
			{
				if (Map[yPos - 2][xPos] == 0 || Map[yPos - 2][xPos] == 2)
				{
					Map[yPos - 1][xPos] += 1;//人物向上
					Map[yPos][xPos] -= 4;//人物原来位置的图案转换
					Map[yPos - 2][xPos] += 3;
				}
			}

			break;
		case's':
			if (Map[yPos + 1][xPos] == 0 || Map[yPos + 1][xPos] == 2)
			{
				Map[yPos + 1][xPos] += 4;//人物向下
				Map[yPos][xPos] -= 4;//人物原来位置的图案转换
			}
			else if (Map[yPos + 1][xPos] == 3)
			{
				if (Map[yPos + 2][xPos] == 0 || Map[yPos + 2][xPos] == 2)
				{
					Map[yPos][xPos] -= 4;
					Map[yPos + 1][xPos] += 1;
					Map[yPos + 2][xPos] += 3;
				}
				
			}

			break;
		case'a':
			if (Map[yPos][xPos - 1] == 0 || Map[yPos][xPos - 1] == 2)
			{
				Map[yPos][xPos - 1] += 4;//人物向左
				Map[yPos][xPos] -= 4;//人物原来位置的图案转换
			}
			else if (Map[yPos][xPos - 1] == 3)
			{
				if (Map[yPos][xPos - 2] == 0 || Map[yPos][xPos - 2] == 2)
				{
					Map[yPos][xPos] -= 4;
					Map[yPos][xPos - 1] += 1;
					Map[yPos][xPos - 2] += 3;
				}
				
			}

			break;
		case'd':
			if (Map[yPos][xPos + 1] == 0 || Map[yPos][xPos + 1] == 2)
			{
				Map[yPos][xPos + 1] += 4;//人物向右
				Map[yPos][xPos] -= 4;//人物原来位置的图案转换
			}
			else if (Map[yPos][xPos + 1] == 3)
			{
				if (Map[yPos][xPos + 2] == 0 || Map[yPos][xPos + 2] == 2)
				{
					Map[yPos][xPos] -= 4;
					Map[yPos][xPos + 1] += 1;
					Map[yPos][xPos + 2] += 3;
				}
				
			}
			break;
		}
	}
	system("pause");
}

