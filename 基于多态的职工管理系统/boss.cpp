#include<iostream>
#include"worker.h"
#include"boss.h"
using namespace std;
void Boss::showInfo()//显示个人信息
{
	cout << "职工编号：" << this->m_Id << "\t职工姓名" << this->m_Name << "\t岗位:" << this->getDeptName()
		<< "\t岗位职责：管理公司所有事物" << endl;
}
string Boss::getDeptName()
{
	return "老板";
}

Boss::Boss(int id, int did, string name)
{
	this->m_DeptId = did;
	this->m_Id = id;
	this->m_Name = name;
} 
void Boss::as() { cout << "hello"; }