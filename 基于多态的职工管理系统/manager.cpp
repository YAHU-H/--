#include<iostream>
#include"worker.h"
#include"manager.h"
using namespace std;

Manager::Manager(int id, int did, string name, int baseSalary, int bonus)
{
	this->m_Id = id;
	this->m_Name = name;
	this->m_DeptId = did;
	this->m_SalaryBase = baseSalary;
	this->m_SalaryExtra1 = bonus;
}

void Manager::showInfo()
{
	cout << "职工编号：" << this->m_Id << "\t职工姓名：" << this->m_Name
		<< "\t岗位：" << this->getDeptName()
		<< "\t岗位职责：给下属派发任务"
		<< "\t工资：" << this->calculateSalary() << "元" << endl;
}

string Manager::getDeptName()
{
	return "经理";
}

double Manager::calculateSalary()
{
	return m_SalaryBase + m_SalaryExtra1;
}
