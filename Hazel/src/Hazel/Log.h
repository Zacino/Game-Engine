#pragma once

#include <memory>
#include "Core.h"

#include <spdlog/spdlog.h>
#include <spdlog/fmt/ostr.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>

namespace Hazel
{
    class  Log
    {
    private:
        // 这里只是在.h声明了静态变量，仅在类里声明，并不会为它分配内存
        // 真正给静态成员分配内存空间， 必须在某个 cpp 文件里写一次：
        static std::shared_ptr<spdlog::logger> s_CoreLogger;
		static std::shared_ptr<spdlog::logger> s_ClientLogger;

    public:
        static void Init();
        inline static std::shared_ptr<spdlog::logger>& GetCoreLogger() { return s_CoreLogger; }
        inline static std::shared_ptr<spdlog::logger>& GetClientLogger() { return s_ClientLogger; }

    };
    
    
} // namespace Hazel

// core log
#define HZ_CORE_TRACE(...)         ::Hazel::Log::GetCoreLogger()->trace(__VA_ARGS__);
#define HZ_CORE_INFO(...)           ::Hazel::Log::GetCoreLogger()->info(__VA_ARGS__);		
#define HZ_CORE_WARN(...)           ::Hazel::Log::GetCoreLogger()->warn(__VA_ARGS__);		
#define HZ_CORE_ERROR(...)         ::Hazel::Log::GetCoreLogger()->error(__VA_ARGS__);
#define HZ_CORE_CRITICAL(...)    ::Hazel::Log::GetCoreLogger()->critical(__VA_ARGS__);


// clientZ
#define HZ_TRACE(...)                  ::Hazel::Log::GetClientLogger()->trace(__VA_ARGS__);
#define HZ_INFO(...)                    ::Hazel::Log::GetClientLogger()->info(__VA_ARGS__);
#define HZ_WARN(...)                    ::Hazel::Log::GetClientLogger()->warn(__VA_ARGS__);
#define HZ_ERROR(...)                  ::Hazel::Log::GetClientLogger()->error(__VA_ARGS__);
#define HZ_CRITICAL(...)             ::Hazel::Log::GetClientLogger()->critical(__VA_ARGS__);