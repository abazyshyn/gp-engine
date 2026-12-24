#pragma once

#include <memory>
#include <chrono>
#include <utility>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <filesystem>
#include <functional>

#include <map>
#include <array>
#include <queue>
#include <string>
#include <string.h>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <unordered_set>

#include <mutex>
#include <thread>
#include <future>
#include <condition_variable>

#ifdef ENGINE_PLATFORM_WINDOWS
#include <windows.h>
#include <d3d11.h>
#include <directxmath.h>
#include <d3dcompiler.h>
using namespace DirectX;
#endif

#include "utils/common.h"
