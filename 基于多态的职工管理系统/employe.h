#pragma once
#include<iostream>
#include"worker.h"
using namespace std;
class Employe :public Worker
{
public:
	Employe(int id, int did, string name, int baseSalary, int hourlyWage, int workHours);
	virtual void showInfo();
	virtual string getDeptName();
	virtual double calculateSalary();
};
