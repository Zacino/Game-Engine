#pragma once

#include "Base.h"
#include "Hazel/Events/Event.h"
#include "Hazel/Core/Timestep.h"

namespace Hazel {

    /**
     * 把应用里的一个功能域（游戏逻辑、UI、调试、编辑器面板、特效…）封装成可挂载/卸载的模块，提供统一的生命周期与事件接口，避免“巨型 Application”或“到处全局”。
     * 好处
        解耦：每个功能块自洽（输入、更新、渲染各自维护）。  
        组合：按需 Push/Pop；运行时可热插拔（编辑器面板、调试层）。
        顺序：通过栈顺序明确“覆盖/遮挡/优先级”。
     */
	class Layer
	{
	public:
		Layer(const std::string& name = "Layer");
		virtual ~Layer() = default;

		virtual void OnAttach() {}             // 加入栈时
        virtual void OnDetach() {}             // 从栈移除时
        virtual void OnUpdate(Timestep ts) {}              // 每帧更新
        virtual void OnEvent(Event& e) {}  // 事件分发入口
        virtual void OnImGuiRender() {}

		const std::string& GetName() const { return m_DebugName; }
	protected:
		std::string m_DebugName;
	};

}