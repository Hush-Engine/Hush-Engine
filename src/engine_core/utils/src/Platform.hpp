/*! \file Platform.hpp
	\author Alan Ramirez Herrera
	\date 2024-03-03
	\brief Platform detection macros
*/

#pragma once

#include <cstdint>
// NOLINTBEGIN(cppcoreguidelines-macro-usage)

#if defined(_WIN64) || defined(_WIN32)
#define HUSH_PLATFORM_WIN 1
#define HUSH_PLATFORM_LINUX 0
#define HUSH_PLATFORM_OSX 0
#define HUSH_PLATFORM_EMSCRIPTEN 0
#elif defined(__linux__) && !defined(__ANDROID__)
#define HUSH_PLATFORM_LINUX 1
#define HUSH_PLATFORM_WIN 0
#define HUSH_PLATFORM_OSX 0
#define HUSH_PLATFORM_EMSCRIPTEN 0
#elif defined(__APPLE__) && defined(__MACH__)
#define HUSH_PLATFORM_OSX 1
#define HUSH_PLATFORM_EMSCRIPTEN 0
#define HUSH_PLATFORM_LINUX 0
#define HUSH_PLATFORM_WIN 0
#elif defined(__EMSCRIPTEN__)
#define HUSH_PLATFORM_EMSCRIPTEN 1
#define HUSH_PLATFORM_LINUX 0
#define HUSH_PLATFORM_WIN 0
#define HUSH_PLATFORM_OSX 0
#else
#error "Platform not supported"
#endif

#if defined(__clang__)
#define HUSH_COMPILER_CLANG 1
#define HUSH_COMPILER_GCC 0
#define HUSH_COMPILER_MSVC 0
#elif __GNUC__
#define HUSH_COMPILER_CLANG 0
#define HUSH_COMPILER_GCC 1
#define HUSH_COMPILER_MSVC 0
#elif _MSC_VER
#define HUSH_COMPILER_CLANG 0
#define HUSH_COMPILER_GCC 0
#define HUSH_COMPILER_MSVC 1
#else
#error "Unknown compiler"
#endif

#define HUSH_UNUSED(x) (void)x

namespace Hush
{
	/// @brief Enum representing the current platform
	enum class EPlatform : uint8_t
	{
		Win64,
		Linux,
		OSX,
		Emscripten
	};

	/// @brief Get the current platform
	/// @return EPlatform
	constexpr EPlatform GetCurrentPlatform()
	{
#if HUSH_PLATFORM_WIN
		return EPlatform::Win64;
#elif HUSH_PLATFORM_LINUX
		return EPlatform::Linux;
#elif HUSH_PLATFORM_OSX
		return EPlatform::OSX;
#elif HUSH_PLATFORM_EMSCRIPTEN
		return EPlatform::Emscripten;
#else
#error "Platform not supported"
#endif
	}
} // namespace Hush

// NOLINTEND(cppcoreguidelines-macro-usage)
