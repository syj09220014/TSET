#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<conio.h>
//判断
int Judge(int Map[8][8]);
//地图打印
void DrawMap(int Map[8][8]);
//人物定位
void getPostion(int Map[8][8], int* xPos, int* yPos);
//移动
void move(int Map[8][8], int* xPos, int* yPos, int offy, int offx);

int main()
{
	int xPos = 0; int yPos = 0; 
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
		//地图打印
		DrawMap(Map);
		if (Judge(Map))
		{
			printf("通过成功");
			return 0;
		};
		//2.人物定位
		 getPostion(Map, &xPos, &yPos);
		//3.人物移动
		switch (_getch())
		{
			case 'w':move(Map,&xPos,&yPos,-1,0);break;
			case 's':move(Map,&xPos,&yPos,+1,0);break;
			case 'a':move(Map,&xPos,&yPos,0,-1);break;
			case 'd':move(Map,&xPos,&yPos,0,+1); break;
		}			
	}




	
	
	system("pause");
}



void DrawMap(int Map[8][8])
{
	//0是空地，1是墙，2是目的地，3是箱子，4是人物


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
}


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

void getPostion(int Map[8][8],int* xPos, int* yPos)
{
	//2.1人物定位
	for (int i = 0; i < 8; i++) {
		for (int j = 0; j < 8; j++) {
			if (Map[i][j] == 4) {
				*yPos = i;//行
				*xPos = j;//列
			}
		}
	}
	printf("(%d,%d)\n", *yPos, *xPos);
}

void move(int Map[8][8], int* xPos, int* yPos,int offy,int offx)
{
	
		if (Map[*yPos + offy][*xPos+offx] == 0 || Map[*yPos + offy][*xPos+offx] == 2)
		{
			Map[*yPos + offy][*xPos+offx] += 4;//人物向上
			Map[*yPos][*xPos] -= 4;//人物原来位置的图案转换
		}
		//如果有箱子
		else if (Map[*yPos +offy][*xPos+offx] == 3)
		{
			if (Map[*yPos + 2*offy][*xPos+2*offx] == 0 || Map[*yPos + 2*offy][*xPos+2*offx] == 2)
			{
				Map[*yPos + offy][*xPos+offx] += 1;//人物向上
				Map[*yPos][*xPos] -= 4;//人物原来位置的图案转换
				Map[*yPos + 2*offy][*xPos+2*offx] += 3;
			}
		}

	
}
