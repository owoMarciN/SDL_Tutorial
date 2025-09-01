#include "InputManager.h"

InputManager::InputManager() {
    mKeyboardState = SDL_GetKeyboardState(&mKeyLength);

    mPrevKeyboardState = new bool[mKeyLength];

    std::copy(mKeyboardState, mKeyboardState + mKeyLength, mPrevKeyboardState);
}

InputManager::~InputManager() {
    delete[] mPrevKeyboardState;
    mPrevKeyboardState = nullptr;
}

bool InputManager::KeyDown(SDL_Scancode scanCode) {
    return mKeyboardState[scanCode];
}

bool InputManager::KeyPressed(SDL_Scancode scanCode) {
    return (!mPrevKeyboardState[scanCode] && mKeyboardState[scanCode]);
}

bool InputManager::KeyReleased(SDL_Scancode scanCode) {
    return (mPrevKeyboardState[scanCode] && !mKeyboardState[scanCode]);
}

void InputManager::Update() {
    SDL_PumpEvents();
    mKeyboardState = SDL_GetKeyboardState(&mKeyLength);
}

void InputManager::UpdatePrevInput() {
    std::copy(mKeyboardState, mKeyboardState + mKeyLength, mPrevKeyboardState);
}
