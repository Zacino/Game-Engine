
#pragma once

/**
 * todo 什么是上下文环境
 * 画家：你的游戏引擎（包含所有的渲染代码）。
    作画指令：OpenGL函数调用（例如 glDrawArrays, glClearColor）。
    画布：操作系统窗口。
    问题：如果画家直接对着“窗口”这个抽象概念喊“开始画！”，窗口是听不懂的。因为可能有多个画家（多个应用）都想在同一个屏幕上作画，操作系统需要管理谁画在哪里。
    
    渲染上下文：就像画家和画布之间签订的一份工作合同和当前工作状态。它明确了：
    哪个画家（哪个线程/应用程序）有权在此刻作画。
    画家可以使用哪些工具和颜料（OpenGL的版本、功能集、纹理、缓冲区等状态）。
    作品最终要呈现在哪块画布（哪个窗口）上。
 */
namespace Hazel {
	class GraphicsContext
	{
	public:
		virtual void Init() = 0;
		virtual void SwapBuffers() = 0;
	};
}