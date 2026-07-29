#define _CRT_SECURE_NO_WARNINGS
#include <graphics.h>		// 引用图形库头文件
#include <conio.h>
/*
* 15*15
*/
#define NUM 15
#define WIN_NUM 5 //五子棋
//记录15*15个棋盘的棋子情况,0表示没有棋子,1表示黑子,2表示白字
int pieceArr[NUM][NUM] = {0};

void Draw_line() {//划线
	setlinecolor(BLACK);//设置划线颜色
	for (int x = 20; x < 600; x += 40)//画竖线
		line(x, 20, x, 580);
	for (int y = 20; y < 600; y += 40)//画横线
		line(20, y, 580, y);
}
void Draw_point() {//画点
	setfillcolor(BLACK);
	fillcircle(20 + (4 - 1) * 40, 20 + (4 - 1) * 40, 5);
	fillcircle(20 + (4 - 1) * 40, 20 + (12 - 1) * 40, 5);
	fillcircle(20 + (8 - 1) * 40, 20 + (8 - 1) * 40, 5);
	fillcircle(20 + (12 - 1) * 40, 20 + (4 - 1) * 40, 5);
	fillcircle(20 + (12 - 1) * 40, 20 + (12 - 1) * 40, 5);
}
//true表示黑棋下,false表示白棋下,x,y是坐标
void Draw_piece(bool black,int x,int y) {//画棋
	int i = x / 40;//棋盘坐标
	int j = y / 40;
	if (black) {
		setfillcolor(BLACK);
		pieceArr[i][j] = 1;
	}
	else {
		setfillcolor(WHITE);
		pieceArr[i][j] = 2;
	}
		

	solidcircle(20+i*40, 20+j*40, 15);
}
//只需要判断,刚才下的棋子是否为5子
//判断行,列,45度和135度
int GameOver(int x, int y) {//返回0:游戏继续,1:黑棋赢,2:白棋赢
	x = x / 40;//换算成下标
	y = y / 40;//
	int n = pieceArr[x][y];//得到当前棋子颜色
	if (n == 0)
		return 0;
	int count = 0;
	int i, j;
	//同行的棋子
	for (i = x; i >= 0 && pieceArr[i][y] == n; i--)
		count++;//前面的和当前棋子同色(包括当前棋子)
	for (i = x + 1; i < NUM && pieceArr[i][y] == n; i++)
		count++;//后面的和当前棋子同色
	if (count >= WIN_NUM)
		return n;
	count = 0;//棋子数量计数需要归零
	//同列
	for (j = y; j >= 0 && pieceArr[x][j] == n; j--)//同列向上
		count++;
	for (j = y + 1; j < NUM && pieceArr[x][j] == n; j++)
		count++;
	if (count >= WIN_NUM)
		return n;
	return 0;
}

bool NicePos(int x, int y) {//这个位置是否没有棋子
	int i = x / 40;
	int j = y / 40;
	return pieceArr[i][j] == 0;
}

int main(){
	initgraph(600, 600);	// 创建绘图窗口，大小为 640x480 像素
	loadimage(NULL, _T("1.jpg"));
	Draw_line();
	Draw_point();

	ExMessage m;		// 定义消息变量
	bool black = true;//黑棋先下

	while (true) {
		// 获取一条鼠标消息
		m = getmessage(EX_MOUSE);
		if (m.message == WM_LBUTTONDOWN) {//鼠标左键按下
			if (NicePos(m.x, m.y)) {
				Draw_piece(black, m.x, m.y);
				int n = GameOver(m.x,m.y);
				if (n == 1) {//黑棋赢
					settextstyle(36, 0, _T("Consolas"));
					TCHAR s[] = _T("黑棋赢!");
					outtextxy(250, 0, s);
					break;
				}
				else if (n == 2) {//白棋赢
					settextstyle(36, 0, _T("Consolas"));
					TCHAR s[] = _T("白棋赢");
					outtextxy(250, 0, s);
					break;
				}
				black = !black;//换手
			}
		}
	}

	_getch();				// 按任意键继续
	closegraph();			// 关闭绘图窗口
	return 0;
}
#include <stdio.h>
魔方阵(奇数)
int main() {
#define NUM 9
	int arr[NUM][NUM] = { 0 };
	int row = 0;//行
	int col = NUM / 2;//列
	arr[row][col] = 1;//1放在第1行中间
	for (int i = 2; i <= NUM * NUM; i++) {//当前需要处理的数字
		//if (row == 0) row = NUM - 1;
		//else row--;
		//row = row == 0 ? NUM - 1 : row - 1;//2
		row = (row - 1 + NUM) % NUM;//3 上一行
		col = (col + 1) % NUM;//后一列
		if (arr[row][col] != 0) {//当前格子已经有数据
			row = (row + 2) % NUM;
			col = (col - 1 + NUM) % NUM;
		}
		arr[row][col] = i;
	}

	for (int i = 0; i < NUM; i++) {
		for (int j = 0; j < NUM; j++) {
			printf("%-4d",arr[i][j]);
		}
		printf("\n");
	}

	return 0;
}

/*
* 1.给定一个数字,请构造它的回文数字.例如给定
1234,输出1234321,给定1357输出1357531 
*/
int main() {//1234->4321
	int n;
	scanf("%d",&n);
	int m = n / 10;
	while (n != 0) {
		m = m * 10 + n % 10;
		n /= 10;
	}
	printf("%d\n",m);

	return 0;
}//12321