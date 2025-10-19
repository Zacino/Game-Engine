#include "Window.h"
#include "Base.h"
#include "Platform/Mac/MacWindow.h"

#ifdef HZ_PLATFORM_WINDOWS
	#include "Platform/Windows/MacWindow.h"
#endif

namespace Hazel
{
	Scope<Window> Window::Create(const WindowProps& props)
	{
		return CreateScope<MacWindow>(props);
		// #ifdef HZ_PLATFORM_WINDOWS
		// 	return CreateScope<WindowsWindow>(props);
		// #else
		// 	HZ_CORE_ASSERT(false, "Unknown platform!");
		// 	return nullptr;
		// #endif
	}

}