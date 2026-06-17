#include<iostream>
#include"worker.h"
#include"boss.h"
using namespace std;

Boss::Boss(int id, int did, string name, int fixedSalary)
{
	this->m_Id = id;
	this->m_Name = name;
	this->m_DeptId = did;
	this->m_SalaryBase = fixedSalary;
}

void Boss::showInfo()
{
	cout << "职工编号：" << this->m_Id << "\t职工姓名：" << this->m_Name
		<< "\t岗位：" << this->getDeptName()
		<< "\t岗位职责：管理公司所有事物"
		<< "\t工资：" << this->calculateSalary() << "元" << endl;
}

string Boss::getDeptName()
{
	return "老板";
}

double Boss::calculateSalary()
{
	return m_SalaryBase;
}
