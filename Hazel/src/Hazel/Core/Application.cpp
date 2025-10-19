#include "Application.h"
#include "Base.h"

namespace Hazel
{
// std::bind 可以把一个函数（尤其是类的成员函数）绑定到对象上，生成一个可调用对象
#define BIND_EVENT_FN(x) std::bind(&Application::x, this, std::placeholders::_1)

    Application::Application(/* args */)
    {
        m_Window = std::unique_ptr<Window>(Window::Create());

        // 给window上设置回调函数
        m_Window->SetEventCallback(BIND_EVENT_FN(OnEvent));
    }
    
    Application::~Application()
    {
    }

    void Application::OnEvent(Event& e)
    {
        HZ_CORE_INFO("{0}", e.ToString());
    }

    void Application::Run() 
    {
        while (m_Runing)
        {
            /* code */
            m_Window->OnUpdate();
        }
        
    }


} // namespace Hazel
