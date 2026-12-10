#include "GamepadState.hpp"
#include <SDL3/SDL_gamepad.h>

bool Hush::GamepadState::Connect(uint32_t internalId)
{
	this->m_internalHandle = SDL_OpenGamepad(internalId);
	this->m_internalId = internalId;
	return this->m_internalHandle != nullptr;
}

void Hush::GamepadState::Disconnect()
{
	// This zero-init to mark as available
	SDL_CloseGamepad(reinterpret_cast<SDL_Gamepad *>(this->m_internalHandle));
	(*this) = {};
}

Hush::GamepadButtonState &Hush::GamepadState::GetButtonState(EGamepadButton button)
{
	return this->m_buttons[static_cast<int8_t>(button)];
}

Hush::GamepadButtonState Hush::GamepadState::GetButtonState(EGamepadButton button) const
{
	return this->m_buttons[static_cast<int8_t>(button)];
}

void Hush::GamepadState::SetAxisValue(EGamepadAxis axis, float value)
{
	this->m_axis[static_cast<int8_t>(axis)] = value;
}

float Hush::GamepadState::GetAxisValue(EGamepadAxis axis) const
{
	return this->m_axis[static_cast<int8_t>(axis)];
}
