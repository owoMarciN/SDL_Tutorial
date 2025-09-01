#ifndef _GAME_H_
#define _GAME_H_

#include "Timer.h"
#include "InputManager.h"

class Game {

    public:

        static Game& Instance() {
            static Game sInstance;
            return sInstance;
        }
    
        SDL_Window* mWindow;
        SDL_Renderer* mRenderer;
        SDL_Surface* mIcon;
        bool mQuit;

    private:
        // Used to limit the frame rate
		Timer& mTimer;

        InputManager& mInputManager;

		// Used to catch the event when the user exits the game
		SDL_Event mEvents;

    public:

        void Run();
        bool Init();

    private:

        Game();
        ~Game();

        // Is called before Update, and is used for things that need to be updated first   
		// for example: updating input state                                           
		void EarlyUpdate();
		
		// Used to update entities, all transformations are to be done in this functions 
		void Update();
		
		// Is called after Update and is used for things that need to be updated last    
		// for example: collision detection or resetting the timer                   
		void LateUpdate();

		// Clears the back buffer, and then is used to render all game entities  
		// Is called after Late Update                                           
		void Render();
};

#endif