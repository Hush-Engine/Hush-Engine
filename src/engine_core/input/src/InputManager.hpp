/*! \file InputManager.hpp
	\author Kyn21kx
	\date 2024-02-28
	\brief Receives the input information of the application and makes it available through static methods
*/

#pragma once
#include "definitions/GamepadButtons.hpp"
#include "definitions/GamepadState.hpp"
#include "definitions/KeyData.hpp"
#include "definitions/KeyStates.hpp"
#include "definitions/MouseButton.hpp"
#include "definitions/MouseData.hpp"
#include <array>
#include <glm/vec2.hpp>
#include <unordered_map>
#include <HushBindings.hpp>
#include <vector>
namespace Hush
{

	enum class [[hush::export]] ECursorLockMode
	{
		Free = 0,
		Locked = 1
	};

	// TODO: This will not be static anymore
	class InputManager
	{
	public:
		static void Init();

		/// @brief Evaluates to true whilst the key is pressed down
		[[hush::export]]
		static bool IsKeyDown(EKeyCode key);

		/// @brief Evaluates to true the frame the key is identified as EKeyState::Pressed
		[[hush::export]]
		static bool IsKeyDownThisFrame(EKeyCode key);

		/// @brief Evaluates to true the frame the key is identified as EKeyState::Release
		[[hush::export]]
		static bool IsKeyUp(EKeyCode key);

		/// @brief Evaluates to true as long as the key is identified asEKeyState::Held
		[[hush::export]]
		static bool IsKeyHeld(EKeyCode key);

		/// @brief Evaluates to true for as long as the mouse button is pressed
		[[hush::export]]
		static bool GetMouseButtonPressed(EMouseButton button);

		[[hush::export]]
		static bool FetchCharThisFrame(char *outChar);

		/// @brief Gets the vector of the mouse's position in pixels
		[[hush::export]]
		static glm::vec2 GetMousePosition();

		/// @brief Gets the vector of the mouse's acceleration in pixels/s^2
		[[hush::export]]
		static glm::vec2 GetMouseAcceleration();

		static const glm::vec2 &GetMouseScrollAcceleration();

		/* Methods to send events from SDL */

		static void SendKeyEvent(KeyCode key, EKeyState state);

		static void SendGamepadButtonEvent(uint32_t internalGamepadId, EGamepadButton button, EKeyState state);

		static void SendMouseButtonEvent(MouseButton mouseButton, EKeyState state);

		static void SendMouseMovementEvent(int32_t posX, int32_t posY, int32_t accelerationX, int32_t accelerationY);

		static void SendWheelEvent(float posX, float posY);

		static void ResetMouseAcceleration();

		static void SendGamepadAxisMotion(uint32_t internalGamepadId, EGamepadAxis axis, float value);

		static void ResetCharData();

		static void SendCharEvent(char pressedChar);

		static void MarkPressedKeysForNextFrame();

		[[hush::export]]
		static void SetCursorLock(ECursorLockMode lockMode);

		static void AddGamepad(uint32_t internalGamepadId);

		static void RemoveGamepad(uint32_t internalGamepadId);

		[[hush::export]]
		static float GetGamepadAxis(size_t controllerIndex, EGamepadAxis axis);

		[[hush::export]]
		static bool IsGamepadButtonDown(size_t controllerIndex, EGamepadButton button);

		[[hush::export]]
		static bool IsGamepadButtonHeld(size_t controllerIndex, EGamepadButton button);

		[[hush::export]]
		static bool IsGamepadButtonDownThisFrame(size_t controllerIndex, EGamepadButton button);

		[[hush::export]]
		static bool IsGamepadButtonUp(size_t controllerIndex, EGamepadButton button);

		static constexpr size_t MAX_GAMEPADS = 7;

	private:
		// TODO: Reserve memory for this map???
		// NOLINTNEXTLINE
		static std::vector<KeyData> S_KEY_DATA_BY_CODE;

		/// @brief This is a guess of an upper limit on gamepads, the assumption is based on max
		/// peripherals on a PC, I doubt any application will use more than 7 gamepads, but who knows
		static std::array<GamepadState, MAX_GAMEPADS> S_GAMEPAD_STATES;

		// NOLINTNEXTLINE
		static MouseData S_MOUSE_DATA;

		// NOLINTNEXTLINE
		static inline char s_lastChar = 0;

		static void UpdateKeyStateFromData(KeyData &keyData, EKeyState incomingState);

		static bool MouseMapContains(EMouseButton button);
	};
} // namespace Hush
