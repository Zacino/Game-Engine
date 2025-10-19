#include "Log.h"

namespace Hazel
{
    // 这个定义告诉链接器：“这里有一个全局静态成员变量 s_CoreLogger，它在 Hazel::Log 里。”
    std::shared_ptr<spdlog::logger> Log::s_CoreLogger;
	std::shared_ptr<spdlog::logger> Log::s_ClientLogger;

    void Log::Init() 
    {
        spdlog::set_pattern("%^[%T] %n: %v%$");
        s_CoreLogger = spdlog::stdout_color_mt("HAZEL");
        s_CoreLogger->set_level(spdlog::level::trace);

        s_ClientLogger = spdlog::stdout_color_mt("APP");
        s_ClientLogger->set_level(spdlog::level::trace);
    }

} // namespace Hazel
