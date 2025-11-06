#include <Hazel.h>// 引入 Hazel 的头文件（PUBLIC 已经让我们能找到它）

#include <imgui.h>

class ExampleLayer : public Hazel::Layer
{
private:
    /* data */
public:
    ExampleLayer(): Layer("Example"){}

    void OnUpdate() override
    {
        // HZ_INFO("ExampleLayer::Update");
    }

    void OnEvent(Hazel::Event& e) override
    {
        // HZ_TRACE("{0}", e.ToString());
    }

    virtual void OnImGuiRender() override
	{
		ImGui::Begin("Test");
		ImGui::Text("Hello World");
		ImGui::End();
	}
};


class SandboxApp : public Hazel::Application
{
private:
    /* data */
public:
    SandboxApp(/* args */);
    ~SandboxApp();
};

SandboxApp::SandboxApp(/* args */)
{
    PushLayer(new ExampleLayer());
}

SandboxApp::~SandboxApp()
{
}

// 外部定义 + 链接回调」
// todo 理解：这里为什么不把CreateApplication变成虚拟的，然后用sandbox实现呢
Hazel::Application* Hazel::CreateApplication() {
    return new SandboxApp();
}

