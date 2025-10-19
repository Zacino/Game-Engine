#pragma once
/**
 * Base.h 只包含引擎的基础定义
 * 
 * 引擎自己的基础代码   
 * 提供全局基础设施，定义宏、类型
 */

# include "hzpch.h"
#include "Hazel/Core/Log.h"
#include "Hazel/Core/Assert.h"

#define BIT(x) (1 << x)

namespace Hazel
{

    template<typename T>
	using Scope = std::unique_ptr<T>;
	template<typename T, typename ... Args>
	constexpr Scope<T> CreateScope(Args&& ... args)
	{
		return std::make_unique<T>( std::forward<Args>(args)... );
	}
} // namespace name
    
