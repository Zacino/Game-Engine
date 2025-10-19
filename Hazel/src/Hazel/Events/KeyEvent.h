#pragma once

#include "Event.h"
#include "Hazel/Core/KeyCodes.h"



namespace Hazel {

    /**
     * 继承层次：Event ← KeyEvent ← (KeyPressedEvent, KeyReleasedEvent, KeyTypedEvent)。
     *               这样把键相关共同数据（m_KeyCode）抽到 KeyEvent，减少重复代码。
     * 宏化类型/类别：使用宏简化重复代码，统一接口（GetEventType()、GetName()、GetCategoryFlags()），
     *                       方便事件分发器做快速类型判断而无需 dynamic_cast。
     * 位掩码分类（Category）：按位或将事件分组（比如键盘既属于 Keyboard 也属于 Input），
     *                                     便于写通用处理逻辑（if (event.IsInCategory(EventCategoryInput))）。
     */
    
    /**
     * ！！ 本质改变了两件事：1：可访问性  2：隐式转换
     * public 继承：表示 is-a 关系，派生类是基类的一种，外部可以把派生类对象当基类使用（允许隐式向上转换）。
     *                      基类 public → 派生 public，基类 protected → 派生 protected。
     * protected 继承：基类到派生类的成员对派生类和其子类可见，对外不可见。用得很少。
     *                          基类 public/protected → 派生中变成 protected。
     * private 继承：外部不能把派生类当成基类。
     *                        基类 public/protected → 在派生中都变成 private（对派生外部不可见，但派生类内部仍可访问原本的 protected/public 成员）。
     */
    // keyevent的基类
	class KeyEvent : public Event
	{
	protected: // 仅对派生类可见
        KeyCode m_KeyCode;
		KeyEvent(const KeyCode keycode): m_KeyCode(keycode) {} // 构造函数

	public:
		KeyCode GetKeyCode() const { return m_KeyCode; }


        /**
         * 被编译器宏展开
         * virtual int GetCategoryFlags() const override { 
                return EventCategoryKeyboard | EventCategoryInput; 
            }
        * 返回一个整型值，这个值等于 EventCategoryKeyboard 和 EventCategoryInput 按位或的结果。
        * 在enum类别中，每个类是一个单独的“二进制位”。
        */
		EVENT_CLASS_CATEGORY(EventCategoryKeyboard | EventCategoryInput)
	};

    // KeyPressedEvent 继承自 KeyEvent，
    // 表示“按键按下”事件。因为继承了 KeyEvent，它自动有 GetKeyCode()、类别信息等。
	class KeyPressedEvent : public KeyEvent
	{
	public:
        // 先调用基类构造，再初始化派生类成员的典型构造顺序。
		KeyPressedEvent(const KeyCode keycode, bool isRepeat = false)
			: KeyEvent(keycode), m_IsRepeat(isRepeat) {}

		bool IsRepeat() const { return m_IsRepeat; }

        // 重写基类override
		std::string ToString() const override
		{
			std::stringstream ss;
			ss << "KeyPressedEvent: " << m_KeyCode << " (repeat = " << m_IsRepeat << ")";
			return ss.str();
		}

		EVENT_CLASS_TYPE(KeyPressed)
	private:
		bool m_IsRepeat;
	};

	class KeyReleasedEvent : public KeyEvent
	{
	public:
		KeyReleasedEvent(const KeyCode keycode)
			: KeyEvent(keycode) {}

		std::string ToString() const override
		{
			std::stringstream ss;
			ss << "KeyReleasedEvent: " << m_KeyCode;
			return ss.str();
		}

		EVENT_CLASS_TYPE(KeyReleased)
	};

	class KeyTypedEvent : public KeyEvent
	{
	public:
		KeyTypedEvent(const KeyCode keycode)
			: KeyEvent(keycode) {}

		std::string ToString() const override
		{
			std::stringstream ss;
			ss << "KeyTypedEvent: " << m_KeyCode;
			return ss.str();
		}

		EVENT_CLASS_TYPE(KeyTyped)
	};
}