#include<iostream>
using namespace std;
#include"wokerManager.h"
#include"worker.h"
#include"employe.h"
#include"manager.h"
#include"boss.h"
int main()
{
	system("chcp 65001 > nul");//切换控制台为UTF-8编码，正常显示中文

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
			
			break;
		case 2:
			wm.showworker();
			break;
		case 3:
			wm.Del_Emp();
			break;
		case 4:
			wm.Mod_Emp();
			break;
		case 5:
			wm.find();
			break;
		case 6:
			wm.sort_emp();
			break;
		case 7:
			wm.cleamfell();
			break;
		case 8:
			wm.showByDept();
			break;
			default:
				system("cls");
				break;
		}












	}
	


	system("pause");
	return 0;
}
