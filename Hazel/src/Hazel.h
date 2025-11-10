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

// // ---Entry Point---------------------
// #include "Hazel/Core/EntryPoint.h"
// // -----------------------------------

#include "Hazel/Core/Input.h"
#include "Hazel/Core/KeyCodes.h"
#include "Hazel/Core/MouseCodes.h"

#include "Hazel/ImGui/ImGuiLayer.h"

// ---Renderer------------------------
#include "Hazel/Renderer/Renderer.h"
#include "Hazel/Renderer/Renderer2D.h"
#include "Hazel/Renderer/RenderCommand.h"

#include "Hazel/Renderer/Buffer.h"
#include "Hazel/Renderer/Shader.h"
#include "Hazel/Renderer/Texture.h"
#include "Hazel/Renderer/VertexArray.h"

#include "Hazel/Renderer/OrthographicCamera.h"
#include "Hazel/Renderer/OrthographicCameraController.h"
// -----------------------------------


