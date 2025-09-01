#ifndef _INPUT_MANAGER_H_
#define _INPUT_MANAGER_H_

#include "main.h"

class InputManager {

    public:

        static InputManager& Instance() {
            static InputManager sInstance;
            return sInstance;
        }

    private:

        bool* mPrevKeyboardState;

        const bool* mKeyboardState;

        int mKeyLength;
        
    public:

        bool KeyDown(SDL_Scancode scanCode); 
        bool KeyPressed(SDL_Scancode scanCode);
        bool KeyReleased(SDL_Scancode scanCode);

        // Extend to update MousePos
        void Update();
        void UpdatePrevInput();


    private:

        InputManager();
        ~InputManager();
};

#endif