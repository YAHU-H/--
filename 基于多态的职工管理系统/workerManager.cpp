#include"wokerManager.h"
#include"worker.h"
#include"employe.h"
#include"manager.h"
#include"boss.h"
#include<fstream>
#define FILENAME "empfile.txt"
WorkerManager::WorkerManager()
{ 
	ifstream ifs;
	ifs.open(FILENAME, ios::in);
	if (!ifs.is_open())
	{
		//cout << "文件不存在" << endl;
		this->m_Empnum = 0;
		this->m_EmpArray = NULL;
		this->m_FileIsEmpty = true;
		ifs.close();
		return;
	}
	char ch;
	ifs >> ch;
	if (ifs.eof())
	{
		//文件为空
		//cout << "文件没有记录" << endl;
		this->m_Empnum = 0;
		this->m_EmpArray = NULL;
		this->m_FileIsEmpty = true;
		ifs.close();
		return;

	}
	
	
	int num = this->get_empnum();
	//cout << "职工人数为:" << num << endl;
	this->m_Empnum = num;
	this->m_EmpArray = NULL;

	this->m_EmpArray = new Worker * [this->m_Empnum];
	this->intt_emp();
	


	
	
	
	
	
	/*this->m_Empnum = 0;
	this->m_EmpArray = NULL;*/
}
void WorkerManager::Show_Menu()
{
	cout << "*************************************************************************" << endl;
	cout << "**********************欢迎使用职工管理系统*******************************" << endl;
	cout << "**********************  0.退出管理系统  *********************************" << endl;
	cout << "**********************  1.增加职工信息  *********************************" << endl;
	cout << "**********************  2.显示职工信息  *********************************" << endl;
	cout << "**********************  3.删除职工信息  *********************************" << endl;
	cout << "**********************  4.修改职工信息  *********************************" << endl;
	cout << "**********************  5.查找职工信息  *********************************" << endl;
	cout << "**********************  6.按照牌号排序  *********************************" << endl;
	cout << "**********************  7.清空所有文档  *********************************" << endl;
	cout << "*************************************************************************" << endl;
	cout << "*************************************************************************" << endl;
}
void WorkerManager::exitSystem()
{
	system("cls");
	for (int i = 0; i < this->m_Empnum; i++)
	{
		delete this->m_EmpArray[i];
	}
	delete this->m_EmpArray;
	cout << "欢迎下次使用" << endl;
	system("pause");
	exit(0);//退出系统
}
WorkerManager::~WorkerManager()
{ 
}
void WorkerManager::addworker()
{
	cout << "请输入要添加的职工数量：" << endl;
	int addnum;
	cin >> addnum;
	if (addnum > 0)
	{
		int newsize = this->m_Empnum + addnum;

		Worker** newemp = new Worker * [newsize];
		if (this->m_EmpArray != NULL)
		{
			for (int i = 0; i < this->m_Empnum; i++)
			{
				newemp[i] = this->m_EmpArray[i];
			}
		}
		for (int i = 0; i < addnum; i++)
		{
			int dselect; int id; string name;
			cout << "请输入要添加第" << i + 1 << "个职工的编号：" << endl;
			cin >> id;
			cout << "请输入要添加第" << i + 1 << "个职工的姓名：" << endl;
			cin >> name;

			cout << "请输入要添加职工的岗位" << endl;
			cout << "1.老板" << endl;
			cout << "2.经理" << endl;
			cout << "3.员工" << endl;
			cin >> dselect;
			Worker* worker = NULL;
			switch (dselect)
			{
			case 1:
				worker = new Boss(id,1,name);
				break;
			case 2:
				worker = new Manager(id, 2, name);
				break;
			case 3:
				worker = new Employe(id, 3, name);
				break;
			default:
				break;
			}
			newemp[i + this->m_Empnum] = worker;
			
		}
		delete[] this->m_EmpArray;
		this->m_EmpArray = newemp;
		this->m_Empnum = newsize;
		this->m_FileIsEmpty = false;
		system("cls");
		save();
		cout << "成功添加" << endl;
	}
	else
	{
		cout << "输入有误" << endl;
	}
	system("pause");
	system("cls");

}
void WorkerManager::showworker()
{
	system("cls");
	if (this->m_FileIsEmpty)
	{
		cout << "文件为空" << endl;
     }
    else if (this->m_Empnum == 0)
	{
		cout << "还没记录人数" << endl;
	}
	else
	{


		for (int i = 0; i < this->m_Empnum; i++)
		{
			this->m_EmpArray[i]->showInfo();
		}
	}
		cout << "按任意键返回" << endl;
	
	system("pause");
	system("cls");
}
void WorkerManager::save()
{
	ofstream ofs;
	ofs.open(FILENAME, ios::out);
	for (int i = 0; i < this->m_Empnum; i++)
	{
		ofs << this->m_EmpArray[i]->m_Id << " "
			<< this->m_EmpArray[i]->m_Name << " "
			<< this->m_EmpArray[i]->m_DeptId << endl;
	}
	ofs.close(); 
}
int WorkerManager::get_empnum()
{
	ifstream ifs;
	ifs.open(FILENAME, ios::in);
	int num=0;
	int id; int did; string name;
	while(ifs >> id && ifs >> name && ifs >> did)
	{
		num++;
	}
	ifs.close();
	return num;
}
void WorkerManager::intt_emp()
{
	ifstream ifs;
	ifs.open(FILENAME, ios::in);

	int id; int did; string name;
	int index = 0;
	while (ifs >> id && ifs >> name && ifs >> did)

	{
		Worker* p = NULL;
		if (did == 1)
		{
			p = new Employe(id, did, name);
		}
		if (did == 2)
		{
			p = new Manager(id, did, name);
		}
		if (did == 3)
		{
			p = new Boss(id, did, name);
		}
		this->m_EmpArray[index] = p;
			index++;
	}
	ifs.close();
}
void WorkerManager::Del_Emp()
{
	system("cls");
	int id=0;
	cout << "请输入要删除人员的id" << endl;
	cin >> id;
	if (this->isExist(id))
	{
		for (int i = this->isExist(id); i < this->m_Empnum-1; i++)
		{
			
			this->m_EmpArray[i]->m_Id = this->m_EmpArray[i + 1]->m_Id;
			this->m_EmpArray[i]->m_DeptId = this->m_EmpArray[i + 1]->m_DeptId;
			this->m_EmpArray[i]->m_Name = this->m_EmpArray[i + 1]->m_Name;
		}
		this->m_Empnum--;
		cout << "删除成功" << endl;
		cout << "点击任意键返回" << endl;
		this->save();
		system("pause");
	}
	else
	{
		cout << "删除失败" << endl;
		cout << "点击任意键返回" << endl;
		system("pause");
		system("cls");
	}
	
}
int WorkerManager::isExist(int id)
{
	int index = -1;
	for (int i = 0; i < this->m_Empnum; i++)
	{
		if (this->m_EmpArray[i]->m_Id == id)
		{
			index = i;
			break;
		}
	}
	return  index;
}