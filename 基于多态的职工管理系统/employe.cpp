#include<iostream>
#include<string>
#include"employe.h"
using namespace std;

Employe::Employe(int id,int did,string name)
{
	this->m_Id = id;
	this->m_Name = name;
	this->m_DeptId = did;
	
}
	 void Employe::showInfo()
	{
		 cout << "职工编号：" << this->m_Id << "\t职工姓名" << this->m_Name << "\t岗位" << this->getDeptName()
			 << "\t岗位职责：完成经理给的任务" << endl;
	}

	 string Employe::getDeptName()
	{
		 return this->m_Name;
	}

