#include<iostream>
#include"worker.h"
#include"manager.h"
using namespace std;
 void Manager::showInfo()//显示个人信息
{
	 cout << "职工编号：" << this->m_Id << "\t职工姓名" << this->m_Name << "\t岗位:" << this->getDeptName()
		 << "\t岗位职责：给下属派发任务" << endl;
}
 string Manager::getDeptName()
 {
	 return "经理";
}
 Manager::Manager(int id, int did,string name)
 {
	 this->m_DeptId = did;
	 this->m_Id = id;
	 this->m_Name = name;
}
