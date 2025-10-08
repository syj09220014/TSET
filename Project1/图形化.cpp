#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<conio.h>
#include<easyx.h>
#include<windows.h>  // 新增：用于窗口控制和按键检测

// 判断是否通关
int Judge(int Map[8][8]);
// 地图打印
void DrawMap(int Map[8][8]);
// 人物定位
void getPostion(int Map[8][8], int* xPos, int* yPos);
// 移动
void move(int Map[8][8], int* xPos, int* yPos, int offy, int offx);

IMAGE img[10];
// 加载图片
void loading();

int main()
{

	int xPos = 0; int yPos = 0;  // 完全保留你的变量名
	int Map[8][8] =//8*45   8*45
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
	initgraph(360, 360);
	loading();

	// 新增：隐藏控制台，消除焦点冲突
	HWND hConsole = GetConsoleWindow();
	ShowWindow(hConsole, SW_HIDE);

	while (1)
	{//清除旧图像
		cleardevice();  // 新增：解决画面残留

		//地图打印
		putimage(0, 0, &img[9]);
		DrawMap(Map);

		if (Judge(Map))
		{
			// 图形化显示通关（保留原printf逻辑）
			printf("通过成功");
			settextcolor(RED);
			settextstyle(24, 0, L"宋体");
			outtextxy(100, 160, L"通过成功！");
			Sleep(2000);
			return 0;
		};
		//2.人物定位
		getPostion(Map, &xPos, &yPos);
		//3.人物移动（替换输入方式，保留你的移动逻辑和变量）
		if (GetAsyncKeyState('W') & 0x8000 || GetAsyncKeyState('w') & 0x8000)
		{
			move(Map, &xPos, &yPos, -1, 0);
			Sleep(150);  // 防连按
		}
		else if (GetAsyncKeyState('S') & 0x8000 || GetAsyncKeyState('s') & 0x8000)
		{
			move(Map, &xPos, &yPos, +1, 0);
			Sleep(150);
		}
		else if (GetAsyncKeyState('A') & 0x8000 || GetAsyncKeyState('a') & 0x8000)
		{
			move(Map, &xPos, &yPos, 0, -1);
			Sleep(150);
		}
		else if (GetAsyncKeyState('D') & 0x8000 || GetAsyncKeyState('d') & 0x8000)
		{
			move(Map, &xPos, &yPos, 0, +1);
			Sleep(150);
		}
		else if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)  // ESC退出
		{
			ShowWindow(hConsole, SW_SHOW);
			closegraph();
			return 0;
		}

		Sleep(10);
	}

	closegraph();
	return 0;
}

// 完全保留你的DrawMap函数（未修改任何变量名和逻辑）
void DrawMap(int Map[8][8])
{
	//0是空地，1是墙，2是目的地，3是箱子，4是人物
	for (int i = 0; i < 8; i++)
	{
		for (int j = 0; j < 8; j++)
		{
			switch (Map[i][j])
			{
			case 0:printf(" "); break;//空地
			case 1:printf("■"); putimage(j * 45, i * 45, &img[8]); break;//墙
			case 2:printf("●"); putimage(j * 45, i * 45, &img[7], SRCAND); putimage(j * 45, i * 45, &img[6], SRCPAINT); break;//目的地
			case 3:printf("★"); putimage(j * 45, i * 45, &img[5], SRCAND); putimage(j * 45, i * 45, &img[4], SRCPAINT); break;//箱子
			case 4:printf("♀"); putimage(j * 45, i * 45, &img[1], SRCAND); putimage(j * 45, i * 45, &img[0], SRCPAINT); break;//人
			case 5:printf("★"); putimage(j * 45, i * 45, &img[3], SRCAND); putimage(j * 45, i * 45, &img[2], SRCPAINT); break;
			case 6:printf("♀"); putimage(j * 45, i * 45, &img[1], SRCAND); putimage(j * 45, i * 45, &img[0], SRCPAINT); break;
			}
		}
		printf("\n");
	}
}

// 完全保留你的Judge函数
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

// 完全保留你的getPostion函数
void getPostion(int Map[8][8], int* xPos, int* yPos)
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

// 完全保留你的move函数
void move(int Map[8][8], int* xPos, int* yPos, int offy, int offx)
{

	if (Map[*yPos + offy][*xPos + offx] == 0 || Map[*yPos + offy][*xPos + offx] == 2)
	{
		Map[*yPos + offy][*xPos + offx] += 4;//人物向上
		Map[*yPos][*xPos] -= 4;//人物原来位置的图案转换
	}
	//如果有箱子
	else if (Map[*yPos + offy][*xPos + offx] == 3)
	{
		if (Map[*yPos + 2 * offy][*xPos + 2 * offx] == 0 || Map[*yPos + 2 * offy][*xPos + 2 * offx] == 2)
		{
			Map[*yPos + offy][*xPos + offx] += 1;//人物向上
			Map[*yPos][*xPos] -= 4;//人物原来位置的图案转换
			Map[*yPos + 2 * offy][*xPos + 2 * offx] += 3;
		}
	}
}

// 完全保留你的loading函数
void loading()
{
	loadimage(&img[0], L"bird.bmp");
	loadimage(&img[1], L"birdfb.bmp");
	loadimage(&img[2], L"boom.bmp");
	loadimage(&img[3], L"boomfb.bmp");
	loadimage(&img[4], L"box.bmp");
	loadimage(&img[5], L"boxfb.bmp");
	loadimage(&img[6], L"EndPoint.bmp");
	loadimage(&img[7], L"Endpointfb.bmp");
	loadimage(&img[8], L"wall.bmp");
	loadimage(&img[9], L"Gamebackground.bmp", 360, 360);
}S