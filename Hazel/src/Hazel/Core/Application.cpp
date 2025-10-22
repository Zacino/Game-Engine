#include "Application.h"
#include "Base.h"

namespace Hazel
{
// std::bind 可以把一个函数（尤其是类的成员函数）绑定到对象上，生成一个可调用对象
#define BIND_EVENT_FN(x) std::bind(&Application::x, this, std::placeholders::_1)

    Application* Application::s_Instance = nullptr;

    Application::Application(/* args */)
    {
        // HZ_CORE_ASSERT(!s_Instance, "Application already exists!");
        s_Instance = this;

        m_Window = std::unique_ptr<Window>(Window::Create());

        // 给window上设置回调函数
        m_Window->SetEventCallback(BIND_EVENT_FN(OnEvent));
    }
    
    Application::~Application()
    {
    }

    // 事件派发
    void Application::OnEvent(Event& e)
    {
        HZ_CORE_INFO("{0}", e.ToString());

        // 再把事件给层（逆序，使 Overlay/UI 先吃掉输入）
        for (auto it = m_LayerStack.rbegin(); it != m_LayerStack.rend(); ++it)
		{
			if (e.Handled) 
				break;
			(*it)->OnEvent(e);
		}
    }

    void Application::PushLayer(Layer* layer)
	{
		m_LayerStack.PushLayer(layer);
		layer->OnAttach();
	}

    void Application::PushOverLayer(Layer* layer)
	{
		m_LayerStack.PushOverlay(layer);
		// layer->OnAttach();
	}

    void Application::Run() 
    {
        while (m_Runing)
        {
            // 更新（正序：底层到顶层）
            for (Layer* layer : m_LayerStack)
                layer->OnUpdate();

            m_Window->OnUpdate();
        }
        
    }


} // namespace Hazel
