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
	cout << "**********************  8.部门统计筛选  *********************************" << endl;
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
    delete[] this->m_EmpArray;

	cout << "欢迎下次使用" << endl;
	system("pause");
	exit(0);//退出系统
}
WorkerManager::~WorkerManager()
{ 
    if (this->m_EmpArray != NULL)
    {
        for (int i = 0; i < this->m_Empnum; i++)
        {
            delete this->m_EmpArray[i];
            this->m_EmpArray[i] = NULL;
        }
        delete[] this->m_EmpArray;
        this->m_EmpArray = NULL;
    }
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
			while(true)
			{
				bool d = true;
				cin >> id;
				if (this->m_Empnum != 0)
				{
					for (int j = 0; j < this->m_Empnum; j++)
					{
						if (id == this->m_EmpArray[j]->m_Id)
						{
							cout << "有这编号" << endl;
							cout << "请重新输入" << endl;
							d = false;
							break;
						}
					}
				}
				if (d)
				{
					break;
				}
			}
			cout << "请输入要添加第" << i + 1 << "个职工的姓名：" << endl;
			cin >> name;

			cout << "请输入要添加职工的岗位" << endl;
			cout << "1.老板" << endl;
			cout << "2.经理" << endl;
			cout << "3.员工" << endl;
			cin >> dselect;
			Worker* worker = NULL;
			int baseSalary = 0, extra1 = 0, extra2 = 0;
			switch (dselect)
			{
			case 1:
				cout << "请输入老板固定工资：" << endl;
				cin >> baseSalary;
				worker = new Boss(id, 1, name, baseSalary);
				break;
			case 2:
				cout << "请输入经理基本工资：" << endl;
				cin >> baseSalary;
				cout << "请输入经理绩效奖金：" << endl;
				cin >> extra1;
				worker = new Manager(id, 2, name, baseSalary, extra1);
				break;
			case 3:
				cout << "请输入员工基本工资：" << endl;
				cin >> baseSalary;
				cout << "请输入员工时薪：" << endl;
				cin >> extra1;
				cout << "请输入员工本月工时：" << endl;
				cin >> extra2;
				worker = new Employe(id, 3, name, baseSalary, extra1, extra2);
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
			<< this->m_EmpArray[i]->m_DeptId << " "
			<< this->m_EmpArray[i]->m_SalaryBase << " "
			<< this->m_EmpArray[i]->m_SalaryExtra1 << " "
			<< this->m_EmpArray[i]->m_SalaryExtra2 << endl;
	}
	ofs.close(); 
}
int WorkerManager::get_empnum()
{
	ifstream ifs;
	ifs.open(FILENAME, ios::in);
    int num = 0;
    int id; int did; string name; int s1, s2, s3;
    while (ifs >> id && ifs >> name && ifs >> did && ifs >> s1 && ifs >> s2 && ifs >> s3)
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

    int id; int did; string name; int s1, s2, s3;
	int index = 0;
	while (ifs >> id && ifs >> name && ifs >> did && ifs >> s1 && ifs >> s2 && ifs >> s3)

	{
		Worker* p = NULL;
		if (did == 1)
		{
			p = new Boss(id, did, name, s1);
		}
		else if (did == 2)
		{
			p = new Manager(id, did, name, s1, s2);
		}
		else if (did == 3)
		{
			p = new Employe(id, did, name, s1, s2, s3);
		}
		this->m_EmpArray[index] = p;
		index++;
	}
	ifs.close();
}
void WorkerManager::Del_Emp()
{
	system("cls");
	if (this->m_FileIsEmpty)
	{
		cout << "文件不存在" << endl;
		system("pause");
		system("cls");
	}
	else
	{
		int id = 0;
		cout << "请输入要删除人员的id" << endl;
		cin >> id;
		int idx = this->isExist(id);
		if (idx != -1)
		{
			// 释放被删除的对象
			delete this->m_EmpArray[idx];
			// 向前移动指针
			for (int i = idx; i < this->m_Empnum - 1; i++)
			{
				this->m_EmpArray[i] = this->m_EmpArray[i + 1];
			}
			this->m_EmpArray[this->m_Empnum - 1] = NULL;
			this->m_Empnum--;
			cout << "删除成功" << endl;
			cout << "点击任意键返回" << endl;
			this->save();
			system("pause");
			system("cls");
		}
		else
		{
			cout << "删除失败：未找到该员工" << endl;
			cout << "点击任意键返回" << endl;
			system("pause");
			system("cls");
		}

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
void WorkerManager::Mod_Emp()

{
	if (this->m_FileIsEmpty)
	{
		cout << "文件不存在" << endl;

	}
	else
	{
		cout << "输入要修改员工的编号" << endl;
		int id=0;
		cin >> id;
		int ret = this->isExist(id);
		if (ret != -1)
		{
			delete this->m_EmpArray[ret];
			int newid;
			string newname;
			int newdid;
			cout << "查找到：" << id << "号职工，前请输入新职工号" << endl;
			cin >> newid;
			cout << "输入新名字" << endl;
			cin >> newname;
			cout << "请输入新的岗位" << endl;
			cout << "1.老板" << endl;
			cout << "2.经理" << endl;
			cout << "3.员工" << endl;
			cin >> newdid;
			Worker* p = NULL;
			int baseSalary = 0, extra1 = 0, extra2 = 0;
			switch (newdid)
			{
			case 1:
				cout << "请输入老板固定工资：" << endl;
				cin >> baseSalary;
				p = new Boss(newid, newdid, newname, baseSalary);
				break;
			case 2:
				cout << "请输入经理基本工资：" << endl;
				cin >> baseSalary;
				cout << "请输入经理绩效奖金：" << endl;
				cin >> extra1;
				p = new Manager(newid, newdid, newname, baseSalary, extra1);
				break;
			case 3:
				cout << "请输入员工基本工资：" << endl;
				cin >> baseSalary;
				cout << "请输入员工时薪：" << endl;
				cin >> extra1;
				cout << "请输入员工本月工时：" << endl;
				cin >> extra2;
				p = new Employe(newid, newdid, newname, baseSalary, extra1, extra2);
				break;
			}
			this->m_EmpArray[ret] = p;
			cout << "修改成功" << endl;
			this->save();
		}
		else
			cout << "查无此人" << endl;
	}
	system("pause");
	system("cls");
}
void WorkerManager::find()
{
	if (this->m_FileIsEmpty)
	{
		cout << "文件不存在" << endl;
		system("pause");
		system("cls");
	}
	else
	{
		cout << "请输入查找的方法" << endl;
		int select = -1;
		cout << "1.按照编号" << endl;
		cout << "2.按照姓名" << endl;
		cin >> select;
		
		if (select == 1)
		{
			int id;
			cout << "请输入编号" << endl;
			cin >> id;
			int ret = isExist(id);
				if (ret != -1)
				{
					cout << "查找成功" << endl;
					this->m_EmpArray[ret]->showInfo();
				}
				else
				{
					cout << "查找失败" << endl;
				}
				system("pause");
				system("cls");
		}
		else if (select == 2)
		{
			string name;
			cout << "请输入姓名" << endl;
			cin >> name;
			bool flag = false;
			for (int i = 0; i < this->m_Empnum; i++)
			{
				if (name == this->m_EmpArray[i]->m_Name)
				{
					cout << "查找成功" << endl;
					this->m_EmpArray[i]->showInfo();
					flag = true;
				}
			}
			if (!flag)
			{
				cout << "查找失败"<<endl;
			}
			system("pause");
			system("cls");
		}
		else {
			cout << "输入选项有误会" << endl;
			system("pause");
			system("cls");
		}
	}
	system("pause");
	system("cls");
}
void WorkerManager::sort_emp()
{
	if (this->m_FileIsEmpty)
	{
		cout << "文件不存在" << endl;
		system("pause");
		system("cls");
	}
	else
	{
		cout << "请选择排序方式" << endl;
		cout << "1.按照职工编号升序排" << endl;
		cout << "2.按照职工编号降序排" << endl;
		int select = 0;
		cin >> select;
		for (int i = 0; i < m_Empnum; i++)
		{
			int minormax = i;
			for(int j=i+1;j<this->m_Empnum;j++)
			{
				if (select == 1)
				{
					if (this->m_EmpArray[minormax]->m_Id > this->m_EmpArray[j]->m_Id)
						minormax = j;
					
				}
				else
				{
					if (this->m_EmpArray[minormax]->m_Id < this->m_EmpArray[j]->m_Id)
						minormax = j;
				}
			}
			if (i != minormax)
			{
				Worker* temp = this->m_EmpArray[i];
				this->m_EmpArray[i] = this->m_EmpArray[minormax];
				this->m_EmpArray[minormax] = temp;
			}
		}
		cout << "排序成功" << endl;
		this->save();
		this->showworker();
		
	}
}
void WorkerManager::cleamfell()
{
	if (this->m_FileIsEmpty)
	{
		cout << "文件不存在" << endl;
		system("pause");
		system("cls");
	}



else
	
	
	{
		cout << "是否清空" << endl;
		cout << "1.确定  2.返回" << endl;
		int select = 0;
		cin >> select;
		if (select == 1)
		{
			ofstream ofs(FILENAME, ios::trunc);
			ofs.close();
			if (this->m_EmpArray != NULL)
			{
				for (int i = 0; i < this->m_Empnum; i++)
				{
					delete this->m_EmpArray[i];
					this->m_EmpArray[i] = NULL;

				}
				delete[] this->m_EmpArray;
				this->m_EmpArray = NULL;
				this->m_Empnum = 0;
				this->m_FileIsEmpty = true;

			}
			cout << "清空成功" << endl;

		}


		system("pause");
		system("cls");
	}


}
void WorkerManager::showByDept()
{
	system("cls");
	if (this->m_FileIsEmpty)
	{
		cout << "文件为空" << endl;
		system("pause");
		system("cls");
		return;
	}

	int bossCount = 0, managerCount = 0, employeeCount = 0;
	for (int i = 0; i < this->m_Empnum; i++)
	{
		string dept = this->m_EmpArray[i]->getDeptName();
		if (dept == "老板") bossCount++;
		else if (dept == "经理") managerCount++;
		else if (dept == "员工") employeeCount++;
	}

	cout << "========== 部门人数统计 ==========" << endl;
	cout << "老板人数：" << bossCount << "人" << endl;
	cout << "经理人数：" << managerCount << "人" << endl;
	cout << "员工人数：" << employeeCount << "人" << endl;
	cout << "职工总人数：" << this->m_Empnum << "人" << endl;
	cout << "=================================" << endl;

	cout << "是否查看某部门所有职工？" << endl;
	cout << "1.老板  2.经理  3.员工  0.返回" << endl;
	int select;
	cin >> select;

	if (select >= 1 && select <= 3)
	{
		string target;
		if (select == 1) target = "老板";
		else if (select == 2) target = "经理";
		else target = "员工";

		cout << "======" << target << "列表======" << endl;
		bool found = false;
		for (int i = 0; i < this->m_Empnum; i++)
		{
			if (this->m_EmpArray[i]->getDeptName() == target)
			{
				this->m_EmpArray[i]->showInfo();
				found = true;
			}
		}
		if (!found)
		{
			cout << "该部门暂无职工" << endl;
		}
	}

	system("pause");
	system("cls");
}
