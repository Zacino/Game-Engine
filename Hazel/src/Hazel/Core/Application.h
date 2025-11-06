#pragma once

#include "Base.h"
#include "Window.h"
#include "Layer.h"
#include "LayerStack.h"
#include "Hazel/ImGui/ImGuiLayer.h"
#include "Hazel/Renderer/Shader.h"
#include "Hazel/Renderer/Buffer.h"
#include "Hazel/Renderer/VertexArray.h"
#include "Hazel/Renderer/OrthographicCamera.h"

namespace Hazel
{
    class Application
    {
        private:
            /* data */
        public:
            Application(/* args */);
            virtual ~Application();

            void Run();
            void OnEvent(Event& e);

            void PushLayer(Layer* layer);
            void PushOverlay(Layer* layer);

            Window& GetWindow() { return *m_Window; }

            inline static Application& Get() { return *s_Instance; }

        private:
            std::unique_ptr<Window> m_Window;
            ImGuiLayer* m_ImGuiLayer;
            bool m_Runing = true;
            LayerStack m_LayerStack;

            std::shared_ptr<Shader> m_Shader;
            std::shared_ptr<VertexArray> m_VertexArray;

            std::shared_ptr<Shader> m_BlueShader;
            std::shared_ptr<VertexArray> m_SquareVA;
            OrthographicCamera m_Camera;

            static Application* s_Instance;

    };

    // 这个 CreateApplication() 是定义在 命名空间 Hazel 下的 普通函数，不是类 Application 的成员。
    // 游戏层必须实现的函数，用于创建自己的 App
    /***
     * 在类外（即命名空间或全局作用域）定义函数时，加不加 static 是完全不同的语义（见下文👇）。
     * 类内：属于类，而非对象（可用 Application::CreateApplication() 调用）
     * 类外：如果你在这里加上 static，就会变成“只在当前 cpp 文件可见”的内部函数。
     */
    Application* CreateApplication();
    
} // namespace Hazel
