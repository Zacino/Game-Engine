#pragma once
/**
 * Hazel.h 是 “引擎外部项目的统一入口头文件”
 * 
 * Hazel 引擎内部可能有几十上百个头文件；
 * 但 Sandbox（或其他项目）不应该知道引擎内部的细节；
 * 所以 Hazel 提供一个单一的、干净的头文件，
 */

 // 预编译头
#include "hzpch.h"
#include "Hazel/Core/EntryPoint.h"

#include "Hazel/Core/Base.h"


#include "Hazel/Core/Application.h"
#include "Hazel/Core/Layer.h"
#include "Hazel/Core/LayerStack.h"
#include "Hazel/ImGui/ImGuiLayer.h"


