#pragma once
#include<iostream>
#include"worker.h"
using namespace std;
class Manager :public Worker
{
public:
	virtual void showInfo() ;//显示个人信息
	virtual string getDeptName() ;
	Manager(int id, int did,string name);



};
