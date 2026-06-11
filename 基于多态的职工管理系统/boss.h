#pragma once
#include<iostream>
#include"worker.h"
using namespace std;
class Boss :public Worker
{
public:
	virtual void showInfo();//显示个人信息
	virtual string getDeptName();
	Boss(int id, int did, string name);
	void as();


};