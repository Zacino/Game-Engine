#pragma once
#include "Application.h"
#include "Log.h"

// 我想让引擎管理生命周期 
// 游戏（App）只定义内容，引擎（Engine）负责启动和生命周期。

// 函数声明，extern告诉编译器：这个函数在别的编译单元（别的 .cpp 文件）里定义，不要报“未定义”错误。
// 程序编译好运行首先找main函数
extern Hazel::Application* Hazel::CreateApplication();

int main(int argc, char** argv)
{
    Hazel::Log::Init();
     HZ_CORE_TRACE("hello");
     int a = 5;
     HZ_INFO("hello! Var={0}", a);

    auto app = Hazel::CreateApplication();
    app->Run();
    delete app;
    return 0;
}
