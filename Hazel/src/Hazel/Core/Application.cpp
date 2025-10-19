#include "Application.h"

namespace Hazel
{
    Application::Application(/* args */)
    {
        m_Window = std::unique_ptr<Window>(Window::Create());
    }
    
    Application::~Application()
    {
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
