#include "Game.h"

int main(int argc, char* argv[]) {

    Game& game = Game::Instance();
    game.Run();

    return 0;
}

