#pragma once

/**
 * 加速编译速度，在base里include "hzpch"
 * 
 * pch.h	通用的标准库头文件	加速编译（不用重复编译 STL）
 * 我在cmake里设置里预编译头文件，因此在实现文件（.cpp）里可以省略手动包含
 */

#include <iostream>
#include <memory>
#include <utility>
#include <algorithm>
#include <functional>

#include <string>
#include <sstream>
#include <array>
#include <vector>
#include <unordered_map>
#include <unordered_set>