#pragma once

#include <filesystem>

#define HZ_ENABLE_ASSERTS
#define HZ_CORE_ASSERT(x, msg) { if(!(x)) {HZ_CORE_ERROR(msg); HZ_DEBUGBREAK(); } }

// todo
// #ifdef HZ_ENABLE_ASSERTS

	// 最底层执行宏：真正做“判定 + 打日志 + 断点”
	// type
#define HZ_INTERNAL_ASSERT_IMPL(type, check, msg, ...) { if(!(check)) { HZ##type##ERROR(msg, __VA_ARGS__); HZ_DEBUGBREAK(); } }

// 	// 有msg的版本
// 	#define HZ_INTERNAL_ASSERT_WITH_MSG(type, check, ...) HZ_INTERNAL_ASSERT_IMPL(type, check, "Assertion failed: {0}", __VA_ARGS__)
// 	// 无msg的版本
// 	#define HZ_INTERNAL_ASSERT_NO_MSG(type, check) HZ_INTERNAL_ASSERT_IMPL(type, check, "Assertion '{0}' failed at {1}:{2}", HZ_STRINGIFY_MACRO(check), std::filesystem::path(__FILE__).filename().string(), __LINE__)

// 	// 选择器：根据形参个数，挑 WITH_MSG 或 NO_MSG
// 	#define HZ_INTERNAL_ASSERT_GET_MACRO_NAME(arg1, arg2, macro, ...) macro
// 	#define HZ_INTERNAL_ASSERT_GET_MACRO(...) HZ_EXPAND_MACRO( HZ_INTERNAL_ASSERT_GET_MACRO_NAME(__VA_ARGS__, HZ_INTERNAL_ASSERT_WITH_MSG, HZ_INTERNAL_ASSERT_NO_MSG) )

// 	// Currently accepts at least the condition and one additional parameter (the message) being optional
// 	#define HZ_ASSERT(...) HZ_EXPAND_MACRO( HZ_INTERNAL_ASSERT_GET_MACRO(__VA_ARGS__)(_, __VA_ARGS__) )
// 	#define HZ_CORE_ASSERT(...) HZ_EXPAND_MACRO( HZ_INTERNAL_ASSERT_GET_MACRO(__VA_ARGS__)(_CORE_, __VA_ARGS__) )
// #else
// 	#define HZ_ASSERT(...)
// 	#define HZ_CORE_ASSERT(...)
// #endif
