#pragma once
#include "definitions/GamepadButtons.hpp"
#include "definitions/KeyStates.hpp"
#include <array>
#include <cstdint>
#include <span>
namespace Hush
{
	struct GamepadButtonState
	{
		EGamepadButton button = EGamepadButton::Invalid;
		EKeyState currentState = EKeyState::None;
		EKeyState previousState = EKeyState::None;
	};

	struct GamepadInternal;

	class GamepadState
	{
	private:
		static inline constexpr size_t GAMEPAD_BTN_COUNT = static_cast<size_t>(EGamepadButton::Max);
		static inline constexpr size_t GAMEPAD_AXIS_COUNT = static_cast<size_t>(EGamepadAxis::Max);

	public:
		bool Connect(uint32_t internalId);

		void Disconnect();

		GamepadButtonState &GetButtonState(EGamepadButton button);

		[[nodiscard]]
		// This struct is really small, so no ref version is okay for const
		GamepadButtonState GetButtonState(EGamepadButton button) const;

		void SetAxisValue(EGamepadAxis axis, float value);

		[[nodiscard]]
		float GetAxisValue(EGamepadAxis axis) const;

		std::span<GamepadButtonState, GAMEPAD_BTN_COUNT> GetButtonStates()
		{
			return this->m_buttons;
		}

		std::span<float, GAMEPAD_AXIS_COUNT> GetAllAxis()
		{
			return this->m_axis;
		}

		[[nodiscard]]
		uint32_t GetInternalId() const
		{
			return this->m_internalId;
		}

	private:
		std::array<GamepadButtonState, GAMEPAD_BTN_COUNT> m_buttons{};
		std::array<float, GAMEPAD_AXIS_COUNT> m_axis{};
		/// @brief A reference to its SDLGamepad open pointer
		void *m_internalHandle = nullptr;
		/// @brief The Id through which SDL identifies this gamepad
		uint32_t m_internalId = 0;
		// Buttons are handled on a per-call level(?
	};

} // namespace Hush
