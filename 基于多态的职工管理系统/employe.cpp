#include<iostream>
#include<string>
#include"employe.h"
using namespace std;

Employe::Employe(int id, int did, string name, int baseSalary, int hourlyWage, int workHours)
{
	this->m_Id = id;
	this->m_Name = name;
	this->m_DeptId = did;
	this->m_SalaryBase = baseSalary;
	this->m_SalaryExtra1 = hourlyWage;
	this->m_SalaryExtra2 = workHours;
}

void Employe::showInfo()
{
	cout << "职工编号：" << this->m_Id << "\t职工姓名：" << this->m_Name
		<< "\t岗位：" << this->getDeptName()
		<< "\t岗位职责：完成经理给的任务"
		<< "\t工资：" << this->calculateSalary() << "元" << endl;
}

string Employe::getDeptName()
{
	return "员工";
}

double Employe::calculateSalary()
{
	return m_SalaryBase + m_SalaryExtra1 * m_SalaryExtra2;
}
