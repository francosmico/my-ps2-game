#pragma once

#include <tyra>

namespace Racer {

class RacerGame : public Tyra::Game {
 public:
  RacerGame(Tyra::Engine* engine);
  ~RacerGame();

  void init();
  void loop();

 private:
 
  void loadTexture();
  void loadSprite();
  void loadAndaluz();

  Tyra::Engine* engine;
  Tyra::Pad* pad;

  Tyra::Sprite sprite;
  Tyra::Sprite spriteAndaluz;
  
  Tyra::Sprite* gatoSprite;
  Tyra::Texture* gatoTexture;
};

}  // namespace Racer
