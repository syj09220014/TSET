#include<stdio.h>
#include<easyx.h>//图形界面库的头文件
#include<Windows.h>
int main()
{ //单位px,窗口
	initgraph(600, 600);

/*贴图三部曲 图片==数据
	1.创建变量存储数据/图片
	int val;  IMAGE img;
	2.从电脑加载图片存入变量/从何键盘获取数据存入变量
	scanf     loadimage(存储图片的变量,图片的位置)
	3.根据变量展示数据/图片
	printf      putimage(x,y,图片变量的地址) x,y为坐标
	
	*/
	IMAGE img;//方案一：根据图片调整窗口大小
				//方案二：在加载图片时候，可以设置图片大小
	loadimage(&img, L"蕾米莉亚.jpeg",600,600);
	putimage(0, 0, &img);
	system("pause");
	return 0;
	
}
