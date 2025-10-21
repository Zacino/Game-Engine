#pragma once

#include "Base.h"
#include "Layer.h"


namespace Hazel {

    /**
     * 维护一个“顺序稳定”的容器，并记录普通层与**叠加层（Overlay）**的分界点，使得：
        更新：通常正序（底到顶）；
        事件：通常逆序（顶到下，先让最上层吃事件）；
        ImGui/Overlay：永远在最上面绘制，不被其它层覆盖。
     */
	class LayerStack
	{
	public:
		LayerStack() = default;
		~LayerStack();
        /**
         * Overlay 的意义
            定位：永远“压在最上面”的层（调试面板、ImGuiLayer、Gizmo、菜单栏…）。
            行为：先收到事件（可拦截输入），最后绘制（覆盖一切）。
         */
		void PushLayer(Layer* layer);  // 普通层插到分界前
		void PushOverlay(Layer* overlay); // 叠加层插到分界后面
		void PopLayer(Layer* layer);  // 维护分界
		void PopOverlay(Layer* overlay);

		std::vector<Layer*>::iterator begin() { return m_Layers.begin(); }
		std::vector<Layer*>::iterator end() { return m_Layers.end(); }
		std::vector<Layer*>::reverse_iterator rbegin() { return m_Layers.rbegin(); }
		std::vector<Layer*>::reverse_iterator rend() { return m_Layers.rend(); }

		std::vector<Layer*>::const_iterator begin() const { return m_Layers.begin(); }
		std::vector<Layer*>::const_iterator end()	const { return m_Layers.end(); }
		std::vector<Layer*>::const_reverse_iterator rbegin() const { return m_Layers.rbegin(); }
		std::vector<Layer*>::const_reverse_iterator rend() const { return m_Layers.rend(); }
	private:
		std::vector<Layer*> m_Layers;
		unsigned int m_LayerInsertIndex = 0;
	};

}