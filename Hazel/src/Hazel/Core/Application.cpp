#include "Application.h"
#include "Base.h"

#include <glad/glad.h>
#include "Platform/Mac/MacInput.h"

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


        m_ImGuiLayer = new ImGuiLayer();
		PushOverlay(m_ImGuiLayer);
        glGenVertexArrays(1, &m_VertexArray);
		glBindVertexArray(m_VertexArray);

		glGenBuffers(1, &m_VertexBuffer);
		glBindBuffer(GL_ARRAY_BUFFER, m_VertexBuffer);

		float vertices[3 * 3] = {
			-0.5f, -0.5f, 0.0f,
			 0.5f, -0.5f, 0.0f,
			 0.0f,  0.5f, 0.0f
		};

		glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);

		glGenBuffers(1, &m_IndexBuffer);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_IndexBuffer);

		unsigned int indices[3] = { 0, 1, 2 };
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

        std::string vertexSrc = R"(
			#version 330 core
			
			layout(location = 0) in vec3 a_Position;

			out vec3 v_Position;

			void main()
			{
				v_Position = a_Position;
				gl_Position = vec4(a_Position, 1.0);	
			}
		)";

		std::string fragmentSrc = R"(
			#version 330 core
			
			layout(location = 0) out vec4 color;

			in vec3 v_Position;

			void main()
			{
				color = vec4(v_Position * 0.5 + 0.5, 1.0);
			}
		)";
        m_Shader.reset(new Shader(vertexSrc, fragmentSrc));
    }
    
    Application::~Application()
    {
    }

    // 事件派发
    // 底层产生事件时（glfw回调）会生成event实例，然后通过在m_Window设置的回调来到application 里的OnEvent函数处理这个event
    // 这里会遍历层，调用每个层的onEvent函数看每个层是否处理
    // 如果某一层处理，这个event的handle就会为true，事件处理完毕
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

    void Application::PushOverlay(Layer* layer)
	{
		m_LayerStack.PushOverlay(layer);
		layer->OnAttach();
	}

    void Application::Run() 
    {
        while (m_Runing)
        {
            glClearColor(0.1f, 0.1f, 0.1f, 0.5);
			glClear(GL_COLOR_BUFFER_BIT);
            m_Shader->Bind();
            glBindVertexArray(m_VertexArray);
			glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, nullptr);

            // 更新（正序：底层到顶层）
            for (Layer* layer : m_LayerStack)
                layer->OnUpdate();
            
            m_ImGuiLayer->Begin();
			for (Layer* layer : m_LayerStack)
				layer->OnImGuiRender();
			m_ImGuiLayer->End();

            m_Window->OnUpdate();
        }
        
    }


} // namespace Hazel
