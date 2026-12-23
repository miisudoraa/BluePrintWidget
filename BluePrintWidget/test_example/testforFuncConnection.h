#pragma once
#include <any>
#include <string>
#include <vector>
#include <utility>
#include <typeindex>
#include <type_traits>
#include <iostream>

struct FuncDesc
{
	std::string name;
	std::vector<std::type_index> ins;// 每个输入槽的类型
	std::type_index out{ typeid(void) };// 返回类型，void = 无数据输出
	std::any(*invoke)(const std::vector<std::any>&) = nullptr;
};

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

template <class R, class... A>
void deductFuncs(std::string name, R(*func)(A...))//从函数指针推导返回值R与参数A
{
	FuncDesc d;
	d.name = std::move(name);
	d.ins = { std::type_index(typeid(std::decay_t<A>))... };
	d.out = std::type_index(typeid(R));
	d.invoke();
}

//void printContext(参数未知)//模拟输入节点

//void detectParam() 这个是我想加的中间层，模拟两个节点传递参数给一个节点value
//预设函数方法为：先拿到共同的输入节点，判断这个节点方法的参数，先是保证输出的参数跟输入接收的参数要对应上，然后是判断类型：
//比如printContext接收一个str跟一个int 这个是后如果我把getNum传进来了，应该会出现异常(假设int 跟double 不互相转化)


