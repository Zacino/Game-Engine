#include "Application.h"
#include "Base.h"

#include <glad/glad.h>
#include "Platform/Mac/MacInput.h"

namespace Hazel
{
// std::bind 可以把一个函数（尤其是类的成员函数）绑定到对象上，生成一个可调用对象
#define BIND_EVENT_FN(x) std::bind(&Application::x, this, std::placeholders::_1)

    Application* Application::s_Instance = nullptr;

	static GLenum ShaderDataTypeToOpenGLBaseType(ShaderDataType type)
	{
		switch (type)
		{
			case Hazel::ShaderDataType::Float:    return GL_FLOAT;
			case Hazel::ShaderDataType::Float2:   return GL_FLOAT;
			case Hazel::ShaderDataType::Float3:   return GL_FLOAT;
			case Hazel::ShaderDataType::Float4:   return GL_FLOAT;
			case Hazel::ShaderDataType::Mat3:     return GL_FLOAT;
			case Hazel::ShaderDataType::Mat4:     return GL_FLOAT;
			case Hazel::ShaderDataType::Int:      return GL_INT;
			case Hazel::ShaderDataType::Int2:     return GL_INT;
			case Hazel::ShaderDataType::Int3:     return GL_INT;
			case Hazel::ShaderDataType::Int4:     return GL_INT;
			case Hazel::ShaderDataType::Bool:     return GL_BOOL;
		}
		HZ_CORE_ASSERT(false, "Unknown ShaderDataType!");
		return 0;
	}

    Application::Application(/* args */)
    {
        HZ_CORE_ASSERT(!s_Instance, "Application already exists!");
        s_Instance = this;

        m_Window = std::unique_ptr<Window>(Window::Create());
        // 给window上设置回调函数
        m_Window->SetEventCallback(BIND_EVENT_FN(OnEvent));


        m_ImGuiLayer = new ImGuiLayer();
		PushOverlay(m_ImGuiLayer);

        glGenVertexArrays(1, &m_VertexArray);
		glBindVertexArray(m_VertexArray);

		float vertices[3 * 7] = {
			-0.5f, -0.5f, 0.0f, 0.8f, 0.2f, 0.8f, 1.0f,
			 0.5f, -0.5f, 0.0f, 0.2f, 0.3f, 0.8f, 1.0f,
			 0.0f,  0.5f, 0.0f, 0.8f, 0.8f, 0.2f, 1.0f
		};
		m_VertexBuffer.reset(VertexBuffer::Create(vertices, sizeof(vertices)));


		{
			BufferLayout layout = {
				{ ShaderDataType::Float3, "a_Position" },
				{ ShaderDataType::Float4, "a_Color" }
			};
			m_VertexBuffer->SetLayout(layout);
		}
	

		uint32_t index = 0;
		const auto& layout = m_VertexBuffer->GetLayout();
		for (const auto& element : layout)
		{
			glEnableVertexAttribArray(index);
			glVertexAttribPointer(index,
				element.GetComponentCount(),
				ShaderDataTypeToOpenGLBaseType(element.Type),
				element.Normalized ? GL_TRUE : GL_FALSE,
				layout.GetStride(),
				(const void*)element.Offset);
			index++;
		}


		uint32_t indices[3] = { 0, 1, 2 };
		m_IndexBuffer.reset(IndexBuffer::Create(indices, sizeof(indices) / sizeof(uint32_t)));

        std::string vertexSrc = R"(
			#version 330 core
			
			layout(location = 0) in vec3 a_Position;
			layout(location = 1) in vec4 a_Color;

			out vec3 v_Position;
			out vec4 v_Color;

			void main()
			{
				v_Position = a_Position;
				v_Color = a_Color;
				gl_Position = vec4(a_Position, 1.0);	
			}
		)";

		std::string fragmentSrc = R"(
			#version 330 core
			
			layout(location = 0) out vec4 color;

			in vec3 v_Position;
			in vec4 v_Color;

			void main()
			{
				color = vec4(v_Position * 0.5 + 0.5, 1.0);
				color = v_Color;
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
		// 引擎中事件log日志
        // HZ_CORE_INFO("{0}", e.ToString());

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
            glClearColor(0.1f, 0.1f, 0.1f, 0.5);
			glClear(GL_COLOR_BUFFER_BIT);
            m_Shader->Bind();
            glBindVertexArray(m_VertexArray);
			glDrawElements(GL_TRIANGLES, m_IndexBuffer->GetCount(), GL_UNSIGNED_INT, nullptr);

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
