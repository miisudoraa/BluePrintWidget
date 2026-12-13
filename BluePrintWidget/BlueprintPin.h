#pragma once
enum class PinDirection
{
    Input,//输入
    Output//输出
};

enum class PinType
{
    Execution,  // 执行流
    Integer,    // 整数
    Float,      // 浮点数
    String,     // 字符串
    Boolean,    // 布尔值
    Object,     // 对象
    Any         // 任意类型
};
//蓝图编辑窗只负责普通流程图绘制，切换成Flowchart
enum class NodeType
{
    // 普通流程图节点
    Flowchart,          // 纯流程图节点

    // 蓝图节点
    Event,              // 事件节点
    Function,           // 函数节点
    Variable,           // 变量节点
    Operation,          // 运算节点
    Branch,             // 分支节点
    Sequence,           // 顺序执行节点

    // 自定义节点
    Custom              // 自定义节点
};
