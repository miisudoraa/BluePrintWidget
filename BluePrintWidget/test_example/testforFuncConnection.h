#pragma once
#include <any>
#include <string>
#include <vector>
#include <utility>
#include <typeindex>
#include <type_traits>
#include <iostream>
#include <functional>


double getNum()//模拟输出节点1
{
	std::cout << "getNum" << std::endl;
	return 6.28;
}
int getIntNum()//模拟输出节点2
{
	std::cout << "getIntNum" << std::endl;
	return 6;
}
std::string getStr()//模拟输出节点3
{
	std::cout << "getStr" << std::endl;
	return "the number is: ";
}


//void printContext(参数未知)//模拟输入节点

//void detectParam() 这个是我想加的中间层，模拟两个节点传递参数给一个节点value
//预设函数方法为：先拿到共同的输入节点，判断这个节点方法的参数，先是保证输出的参数跟输入接收的参数要对应上，然后是判断类型：
//比如printContext接收一个str跟一个int 这个是后如果我把getNum传进来了，应该会出现异常(假设int 跟double 不互相转化)

//尝试写一下函数指针，仿函数，functional，回调
struct addr
{
	addr(int value) : to_add(value) {}
	int to_add;
	int operator()(int x)
	{
		return x + to_add;
	}

};
void triggerEvent(std::function<int(int)> cb,int value)
{
	cb(value);
}
void test()
{
	int (*funPtr)();
	funPtr = &getIntNum;
	funPtr();

	addr add(5);
	std::cout << "10 + 5 = " << add(10) << std::endl;

	std::function<int(int, int)> func = [](int a, int b) { return a - b; };
	std::cout << "Subtract: " << func(10, 4) << std::endl; 

	triggerEvent([](int x) {
		std::cout << "事件触发，值为: " << x << std::endl;
		return 12;
		}, 42); 
}
