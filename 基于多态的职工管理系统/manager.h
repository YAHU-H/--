#pragma once
#include<iostream>
#include"worker.h"
using namespace std;
class Manager :public Worker
{
public:
	Manager(int id, int did, string name, int baseSalary, int bonus);
	virtual void showInfo();
	virtual string getDeptName();
	virtual double calculateSalary();
};
