#pragma once
#include<iostream>
#include"worker.h"
using namespace std;
class Employe :public Worker
{
public:
	Employe(int,int,string);
	virtual void showInfo();
	
	virtual string getDeptName();





};
