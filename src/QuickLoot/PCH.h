#pragma once

// QuickLoot IE, Skyblivion edition, built into Skyblivion.dll (changed 2026-11-25 from QuickLoot IE 4.1.3
// with the author's permission): the QuickLoot target's own precompiled header. SKSE_SUPPORT_XBYAK is not
// defined, because the plugin's CommonLib is built without it; Util/HookUtil.h copies the patch code itself.
// "logger" is QuickLoot's own log (Util/Log.h), not SKSE's default logger, which is Skyblivion.log.

#include <algorithm>
#include <array>
#include <atomic>
#include <bitset>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <initializer_list>
#include <limits>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <span>
#include <string>
#include <string_view>
#include <thread>
#include <tuple>
#include <type_traits>
#include <typeinfo>
#include <utility>
#include <variant>
#include <vector>

#ifndef NOMINMAX
#	define NOMINMAX
#endif

#pragma warning(push)
#pragma warning(disable: 4702)
#include "RE/Skyrim.h"
#include "SKSE/SKSE.h"
#include <xbyak/xbyak.h>
#pragma warning(pop)

using namespace std::literals::string_view_literals;

#include "Util/Log.h"

// #include <ClibUtil/distribution.hpp>
// #include <ClibUtil/editorID.hpp>
// #include <ClibUtil/numeric.hpp>
// #include <ClibUtil/rng.hpp>
// #include <ClibUtil/simpleINI.hpp>

#include <nlohmann/json.hpp>
using json = nlohmann::json;

#include "Util/Profiler.h"
