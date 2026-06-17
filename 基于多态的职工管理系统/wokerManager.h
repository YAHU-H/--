#pragma once//防止头文件重复包含
#include<iostream>
#include"worker.h"
#include<fstream>
#define FILENAME "empfile.txt"
using namespace std;
class WorkerManager
{
public:
	WorkerManager();

	void Show_Menu();
	void exitSystem();
	void addworker();
	void showworker();
	void save();//保存
	int isExist(int id);
	void Del_Emp();
	void cleamfell();
	//获取人数
	int get_empnum();
	//初始化数组
	//修改职工
	void Mod_Emp();
	void intt_emp();
	bool m_FileIsEmpty;
	//纪录职工人数
	int m_Empnum;
	//职工数组的指针
	Worker** m_EmpArray;
	//查找职工
	void find();
	//排序
	void sort_emp();
	//部门统计与筛选
	void showByDept();
    ~WorkerManager();
};
