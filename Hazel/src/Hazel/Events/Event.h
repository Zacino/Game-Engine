#pragma once

// #include "Hazel/Debug/Instrumentor.h"
// #include "Hazel/Core/Base.h"

#include <functional>

#include "Hazel/Core/Base.h"

namespace Hazel {

	// Events in Hazel are currently blocking, meaning when an event occurs it
	// immediately gets dispatched and must be dealt with right then an there.
	// For the future, a better strategy might be to buffer events in an event
	// bus and process them during the "event" part of the update stage.

    // 枚举成员有自己的作用域，必须通过 EventType::WindowClose 访问。
	enum class EventType
	{
		None = 0,
		WindowClose, WindowResize, WindowFocus, WindowLostFocus, WindowMoved,
		AppTick, AppUpdate, AppRender,
		KeyPressed, KeyReleased, KeyTyped,
		MouseButtonPressed, MouseButtonReleased, MouseMoved, MouseScrolled
	};

    // 所有枚举成员都在 同一个全局命名空间 中。
    // 所以每个类别是一个单独的“二进制位”。
	enum EventCategory
	{
		None = 0,
		EventCategoryApplication    = BIT(0),
		EventCategoryInput          = BIT(1),
		EventCategoryKeyboard       = BIT(2),
		EventCategoryMouse          = BIT(3),
		EventCategoryMouseButton    = BIT(4)
	};

// GetStaticType 静态函数，不需要对象 在注册、匹配事件类型、模板或者工厂里使用
// GetEventType() 虚函数，运行时多态
// if (event.GetEventType() == KeyPressedEvent::GetStaticType()) 
#define EVENT_CLASS_TYPE(type) static EventType GetStaticType() { return EventType::type; }\
								virtual EventType GetEventType() const override { return GetStaticType(); }\
								virtual const char* GetName() const override { return #type; }

// 告诉事件系统这个事件属于哪个类别
// 为什么还要定义为virtual,不定义也行
#define EVENT_CLASS_CATEGORY(category) virtual int GetCategoryFlags() const override { return category; }

	/**
	 * event回调流程
	 * --->  GLFW产生事件  
	 * --->  Window 类,内部保存 WindowData.EventCallback(event)
	 * --->  Application (App框架层) SetEventCallback(BIND_EVENT_FN(OnEvent))
	 * --->  OnEvent()调用 EventDispatcher 分发事件到各 Layer
	 * --->  LayerStack每个 Layer 有 OnEvent()反向遍历调用 
	 */
	class Event
	{
	public:
		// = default 表示让编译器生成默认实现。
		virtual ~Event() = default;

		// Handled 是一个标志（flag），表示 事件是否已经被处理过。
		// 默认值是 false → 事件刚创建，还没有任何处理。当监听器处理事件时，可以把它设置为 true：
		bool Handled = false;

		virtual EventType GetEventType() const = 0;
		virtual const char* GetName() const = 0;
		virtual int GetCategoryFlags() const = 0;
		virtual std::string ToString() const { return GetName(); }

		// 当我们需要**判断某个事件是否属于某个类别**时，就用按位与 `&`。
		bool IsInCategory(EventCategory category)
		{
			return GetCategoryFlags() & category;
		}
	};



	// 事件处理
	// 每个 EventDispatcher 只能处理一个事件对象。
	class EventDispatcher
	{
	public:
		EventDispatcher(Event& event)
			: m_Event(event)
		{
		}
		
		// 核心函数：Dispatch 模板
		// 模板参数 T	指定你想处理的事件类型（派生类），比如 KeyPressedEvent。
		// 模板参数 F   表示处理函数类型，可以是 lambda、函数指针或任何可调用对象
		template<typename T, typename F>
		bool Dispatch(const F& func) // 避免把 lambda 或函数对象拷贝一份，提高效率。
		{
			if (m_Event.GetEventType() == T::GetStaticType())
			{
				// static_cast<T&>(m_Event) 把基类引用转换为派生类引用。安全，因为前面已经确认类型匹配。
				// // 我们只知道事件是 Event 类型，但处理函数 func 需要 T& 类型。
				// |= 是 按位或赋值运算符   作用是： 保证如果之前已经被处理过，不会被重置。
				m_Event.Handled |= func(static_cast<T&>(m_Event));
				return true;
			}
			return false;
		}
	private:
		// 持有一个事件对象的引用
		// 避免拷贝事件对象。保证修改 Handled 标志会直接影响原事件对象。
		Event& m_Event;  
	};


	// inline基本作用
	// 1：建议编译器将函数展开 传统函数调用需要：压栈、跳转、返回，开销比较大。对于小函数，编译器可以把函数体直接插入调用处，省去调用开销。
	// 2： 允许在头文件定义函数在 C++ 中，
	// 		 如果你在头文件里定义普通函数，然后多个 .cpp 文件包含这个头，会导致 重复定义链接错误。
	//		 inline 告诉编译器：“允许在多个翻译单元重复定义，我只需要一份链接就好。”
	// 		这也是在 .h 文件里定义 operator<<、模板函数或小函数常用的做法。
	inline std::ostream& operator<<(std::ostream& os, const Event& e)
	{
		return os << e.ToString();
	}

}