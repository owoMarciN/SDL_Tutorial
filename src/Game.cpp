#include "Game.h"

Game::Game(): mTimer(Timer::Instance()), mInputManager(InputManager::Instance()) {
    mQuit = false;

    if (!Init()) {
        mQuit = true;
    }
}

Game::~Game() {
    if (mRenderer) {
        SDL_DestroyRenderer(mRenderer);
        mRenderer = nullptr;
    }

    if (mWindow) {
        SDL_DestroyWindow(mWindow);
        mWindow = nullptr;
    }

    if (mIcon) {
        mIcon = nullptr;
    }

    //MIX_Quit();
    Sound_Quit();
    TTF_Quit();
    SDL_Quit();
}
                               
void Game::EarlyUpdate() {
	// Updating the input state before any other updates are run to make sure the Input check is accurate
	//mInputMgr->Update(); // After adding MousePos
}

void Game::Update() {
	// GameEntity Updates should happen here
}

void Game::LateUpdate() {
	// Any collision detection should happen here
	mInputManager.UpdatePrevInput();
	mTimer.Reset();
}

void Game::Render() {
	// Clears the last frame's render from the back buffer
	//mGraphics->ClearBackBuffer();

	// All other rendering is to happen here

	// Renders the current frame
	//mGraphics->Render();
}

void Game::Run() {
	while (!mQuit) {

		mTimer.Update();

		while(SDL_PollEvent(&mEvents)) {
			// Checks if the user quit the game
			if (mEvents.type == SDL_EVENT_QUIT || mInputManager.KeyPressed(SDL_SCANCODE_ESCAPE)) {
				mQuit = true;
                break;
			}
		}

		// Limits the frame rate to FRAME_RATE
		if(mTimer.DeltaTime() >= (1.0f / FRAME_RATE)) {
			EarlyUpdate();
			Update();
			LateUpdate();
			Render();
		}
	}
}

bool Game::Init() {
	// Initialize SDL Video and Audio
	if (!SDL_Init(SDL_FLAGS)) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"SDL_VIDEO and SDL_AUDIO Initialization Error: %s\n", SDL_GetError());
		return false;
    }

	// Initializing the SDL_ttf library and handling initialization errors
	if (!TTF_Init()) {
		SDL_LogError(SDL_LOG_CATEGORY_ERROR,"TTF Initialization Error: %s\n", SDL_GetError());
		return false;
	}

    // if (!MIX_Init()) { // NO FLAGS YET!!
    //     SDL_LogError(SDL_LOG_CATEGORY_ERROR,"MIXER Initialization Error: %s\n", SDL_GetError());
	// 	return false;
    // }
    
    if (!Sound_Init()) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"TTF Initialization Error: %s\n", Sound_GetError());
		return false;
    }

    mWindow = SDL_CreateWindow(WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT, 0);

    if (!mWindow) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"WINDOW Initialization Error: %s\n", SDL_GetError());
        return false;
    }

    mRenderer = SDL_CreateRenderer(mWindow, NULL);

    if (!mRenderer) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"RENDERER Initialization Error: %s\n", SDL_GetError());
        return false;
    }

    mIcon = IMG_Load("assets/images/C-logo.png");

    if (!mIcon) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"Window Icon asset not loaded: %s\n", SDL_GetError());
        return false;
    }

    if (!SDL_SetWindowIcon(mWindow, mIcon)) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"Window Icon was not set: %s\n", SDL_GetError());
        SDL_DestroySurface(mIcon);
        return false;
    }

    SDL_DestroySurface(mIcon);

	// return true if no errors occurred during initialization
	return true;
}