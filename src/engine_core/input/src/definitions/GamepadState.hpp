#pragma once
#include "definitions/GamepadButtons.hpp"
#include "definitions/KeyStates.hpp"
#include <array>
#include <cstdint>
namespace Hush
{
	struct GamepadButtonState
	{
		EGamepadButton button = EGamepadButton::Invalid;
		EKeyState currentState = EKeyState::None;
		EKeyState previousState = EKeyState::None;
	};

	struct GamepadState
	{
		std::array<GamepadButtonState, static_cast<size_t>(EGamepadButton::Max)> buttons{};
		std::array<float, static_cast<size_t>(EGamepadAxis::Max)> axis{};
		/// @brief A reference to its SDLGamepad open pointer
		void *sdlHandle = nullptr;
		/// @brief The Id through which SDL identifies this gamepad
		uint32_t internalId = 0;
		// Buttons are handled on a per-call level(?
	};

} // namespace Hush
