#pragma once
#include<iostream>
#include"worker.h"
using namespace std;
class Boss :public Worker
{
public:
	Boss(int id, int did, string name, int fixedSalary);
	virtual void showInfo();
	virtual string getDeptName();
	virtual double calculateSalary();
};
