#include "Application.h"
#include "Base.h"

#include "Hazel/Renderer/Renderer.h"
#include "Platform/Mac/MacInput.h"

#include <glfw/glfw3.h>

namespace Hazel
{
// std::bind 可以把一个函数（尤其是类的成员函数）绑定到对象上，生成一个可调用对象
#define BIND_EVENT_FN(x) std::bind(&Application::x, this, std::placeholders::_1)

    Application* Application::s_Instance = nullptr;

    Application::Application(/* args */)
    {
        HZ_CORE_ASSERT(!s_Instance, "Application already exists!");
        s_Instance = this;

        m_Window = std::unique_ptr<Window>(Window::Create());
        // 给window上设置回调函数
        m_Window->SetEventCallback(BIND_EVENT_FN(OnEvent));

        Renderer::Init();

        m_ImGuiLayer = new ImGuiLayer();
		PushOverlay(m_ImGuiLayer);

	}

    // 事件派发
    // 底层产生事件时（glfw回调）会生成event实例，然后通过在m_Window设置的回调来到application 里的OnEvent函数处理这个event
    // 这里会遍历层，调用每个层的onEvent函数看每个层是否处理
    // 如果某一层处理，这个event的handle就会为true，事件处理完毕
    void Application::OnEvent(Event& e)
    {
		// 引擎中事件log日志
        // HZ_CORE_INFO("{0}", e.ToString());
        EventDispatcher dispatcher(e);
		dispatcher.Dispatch<WindowCloseEvent>(BIND_EVENT_FN(OnWindowClose));
        dispatcher.Dispatch<WindowResizeEvent>(BIND_EVENT_FN(OnWindowResize));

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

    void Application::PushOverlay(Layer* layer)
	{
		m_LayerStack.PushOverlay(layer);
		layer->OnAttach();
	}

    void Application::Run() 
    {
        HZ_CORE_INFO("==== Application::Run begin ====");
        while (m_Runing)
        {
            float time = (float)glfwGetTime();
			Timestep timestep = time - m_LastFrameTime;
			m_LastFrameTime = time;

            // 更新（正序：底层到顶层）
            if (!m_Minimized)
			{
				for (Layer* layer : m_LayerStack)
					layer->OnUpdate(timestep);
			}
            
            m_ImGuiLayer->Begin();
			for (Layer* layer : m_LayerStack)
				layer->OnImGuiRender();
			m_ImGuiLayer->End();

            m_Window->OnUpdate();
        }
    }

    bool Application::OnWindowClose(WindowCloseEvent& e)
	{
        m_Runing  =false;
		return true;
	}

    bool Application::OnWindowResize(WindowResizeEvent& e)
	{
		if (e.GetWidth() == 0 || e.GetHeight() == 0)
		{
			m_Minimized = true;
			return false;
		}

		m_Minimized = false;
		Renderer::OnWindowResize(e.GetWidth(), e.GetHeight());

		return false;
	}


} // namespace Hazel
