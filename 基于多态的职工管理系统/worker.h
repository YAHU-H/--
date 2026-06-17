#pragma once
#include<iostream>
#include<string>
using namespace std;
class Worker
{
public:
	virtual void showInfo() = 0;//显示个人信息
	virtual string getDeptName() = 0;
	virtual double calculateSalary() = 0;//计算工资

	int m_Id = 0;
	string m_Name = "";
	int m_DeptId = 0;
	int m_SalaryBase = 0;   // 基本工资/固定工资
	int m_SalaryExtra1 = 0; // 员工：时薪 / 经理：绩效奖金 / 老板：0
	int m_SalaryExtra2 = 0; // 员工：工时 / 经理：0 / 老板：0
};
