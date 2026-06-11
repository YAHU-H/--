#include<iostream>
using namespace std;
#include"wokerManager.h"
#include"worker.h"
#include"employe.h"
#include"manager.h"
#include"boss.h"
int main()
{
	
	WorkerManager wm;
	int choise = 0;
	


	while (true)
	{

		wm.Show_Menu();;
		cout << "请输入你的选项：" << endl;
		cin >> choise;
		switch (choise)
		{
		case 0:
			wm.exitSystem();
			break;
		case 1:
			wm.addworker();
			wm.save();
			break;
		case 2:
			wm.showworker();
			break;
		case 3:
			wm.Del_Emp();
			break;
		case 4:
			break;
		case 5:
			break;
		case 6:
			break;
		case 7:
			break;
			default:
				system("cls");
				break;
		}










	}
	


	system("pause");
	return 0;
}