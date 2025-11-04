#include "hzpch.h"
#include "Hazel/Core/Base.h"

#include <glad/glad.h>
#include "Platform/Mac/MacWindow.h"


#include "Hazel/Events/ApplicationEvent.h"
#include "Hazel/Events/MouseEvent.h"
#include "Hazel/Events/KeyEvent.h"

#include "Platform/OpenGL/OpenGLContext.h"



namespace Hazel {

    static bool s_init = false;

	// GLFW 错误回调函数。它一旦被注册，GLFW 在发生错误时会调用它，把错误码和UTF-8 描述字符串传进来
	static void GLFWErrorCallback(int error, const char* description)
	{
		HZ_CORE_ERROR("GLFW Error ({0}): {1}", error, description);
	}

	MacWindow::MacWindow(const WindowProps& props)
	{
		Init(props);
	}

	MacWindow::~MacWindow()
	{
		Shutdown();
	}

	void MacWindow::Init(const WindowProps& props)
	{
		m_Data.Title = props.Title;
		m_Data.Width = props.Width;
		m_Data.Height = props.Height;

		HZ_CORE_INFO("Creating window {0} ({1}, {2})", props.Title, props.Width, props.Height);

		if (s_init == false)
		{
			glfwInit();
			glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
			glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
			glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
			glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE); // macOS 必须
			// HZ_CORE_ASSERT(success, "Could not initialize GLFW!");

			// glfwSetErrorCallback，接受一个函数指针，函数签名（两个函数的返回类型、参数类型、参数个数、参数顺序都完全一样。）一致即可
			glfwSetErrorCallback(GLFWErrorCallback);
            s_init = true;
		}

        m_Window = glfwCreateWindow((int)props.Width, (int)props.Height, m_Data.Title.c_str(), nullptr, nullptr);
        m_Context = new OpenGLContext(m_Window);
		m_Context->Init();
		int status = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
		// HZ_CORE_INFO("GL Version: {}", (const char*)glGetString(GL_VERSION));
		// HZ_CORE_CRITICAL(status);
		/**
		 * 在 GLFW 里，你可以为每个窗口存一块“用户自定义数据”指针：
		 * 让 GLFW 的 C 接口 能“记住”并访问你 C++ 类（Window）中的自定义数据（m_Data）。
		 */
		glfwSetWindowUserPointer(m_Window, &m_Data);
		SetVSync(true);


		/**
		 * 设置窗口事件回调
		 * 窗口大小被改变（包括用户拖拽或系统缩放）时，GLFW 会自动调用你注册的那个函数。
		 * 注册的回调是lambda
		 * [] 表示这个 lambda 不捕获外部变量（⭐️函数指针兼容）。
		 * 参数 (GLFWwindow* window, int width, int height) 与 GLFW 的要求完全匹配。
		 */
		glfwSetWindowSizeCallback(m_Window, [](GLFWwindow* window, int width, int height)
		{
			// 在任意 GLFW 回调中，都能拿回来之前传递的用户自定义指针
			/**
			 * GLFW 触发窗口事件时，只会回调一个纯 C 函数：
			 * 回调接口的域只能用参数，看不到 m_Data
			 */
			WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
			data.Width = width;
			data.Height = height;
			// 新建 WindowResizeEvent
			WindowResizeEvent event(width, height);
			// ⭐️⭐️ EventCallbacks是一个可执行对象，这里就是直接执行了
			// 这个可执行对象是在application里注册，绑定到onevent上
			data.EventCallback(event);
		});

		glfwSetKeyCallback(m_Window, [](GLFWwindow* window, int key, int scancode, int action, int mods)
		{
			WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

			switch (action)
			{
				case GLFW_PRESS:
				{
					KeyPressedEvent event(key, 0);
					data.EventCallback(event);
					break;
				}
				case GLFW_RELEASE:
				{
					KeyReleasedEvent event(key);
					data.EventCallback(event);
					break;
				}
				case GLFW_REPEAT:
				{
					KeyPressedEvent event(key, true);
					data.EventCallback(event);
					break;
				}
			}
		});

		glfwSetCharCallback(m_Window, [](GLFWwindow* window, unsigned int keycode)
		{
			WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

			KeyTypedEvent event(keycode);
			data.EventCallback(event);
		});

		glfwSetMouseButtonCallback(m_Window, [](GLFWwindow* window, int button, int action, int mods)
		{
			WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

			switch (action)
			{
				case GLFW_PRESS:
				{
					MouseButtonPressedEvent event(button);
					data.EventCallback(event);
					break;
				}
				case GLFW_RELEASE:
				{
					MouseButtonReleasedEvent event(button);
					data.EventCallback(event);
					break;
				}
			}
		});

		glfwSetScrollCallback(m_Window, [](GLFWwindow* window, double xOffset, double yOffset)
		{
			WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

			MouseScrolledEvent event((float)xOffset, (float)yOffset);
			data.EventCallback(event);
		});

		glfwSetCursorPosCallback(m_Window, [](GLFWwindow* window, double xPos, double yPos)
		{
			WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

			MouseMovedEvent event((float)xPos, (float)yPos);
			data.EventCallback(event);
		});
	}


	void MacWindow::Shutdown()
	{
		glfwDestroyWindow(m_Window);
	}

	void MacWindow::OnUpdate()
	{
		glfwPollEvents();
		m_Context->SwapBuffers();
	}

	void MacWindow::SetVSync(bool enabled)
	{
		// HZ_PROFILE_FUNCTION();

		if (enabled)
			glfwSwapInterval(1);
		else
			glfwSwapInterval(0);

		m_Data.VSync = enabled;
	}

	bool MacWindow::IsVSync() const
	{
		return m_Data.VSync;
	}

}
