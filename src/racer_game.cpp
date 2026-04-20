#include "racer_game.hpp"

using Tyra::FileUtils;
using Tyra::PngLoader;

namespace Racer {

using namespace Tyra;

RacerGame::RacerGame(Engine* t_engine) { engine = t_engine; }
RacerGame::~RacerGame() {
  engine->renderer.getTextureRepository().freeBySprite(sprite);
}

void RacerGame::init() {
    
    engine->renderer.setClearScreenColor(Color(32.0F, 32.0F, 32.0F));
    /*
    for (int i = 0; i < 300; i++) {
        graph_wait_vsync(); // Esta es la función nativa de la PS2 para esperar el frame
    }
    TYRA_LOG("Hello!"); 


    const auto& screenSettings = engine->renderer.core.getSettings();
    
    gatoSprite = new Sprite;
    gatoSprite->size.set(112.0F, 112.0F);
    gatoSprite->position.set(screenSettings.getWidth() / 2 - gatoSprite->size.x / 2,
                           screenSettings.getHeight() / 2 - gatoSprite->size.y / 2);

                           
  gatoTexture = engine->renderer.core.texture.repository.add(
      FileUtils::fromCwd("gatos/gatocamara.png"));
  gatoTexture->addLink(gatoSprite->id);
    */
    
  
    /** Sprite contains rectangle information. */
    loadSprite();
    loadAndaluz();

    /** Texture contains png image. */
    loadTexture();
}

void RacerGame::loop() { 
    
auto& pad = engine->pad;
  float velocidad = 3.0F;

  // 1. Leer el estado del joystick izquierdo
  const auto& leftJoy = pad.getLeftJoyPad();
  const auto& rightJoy = pad.getRightJoyPad();

  // 2. Movimiento Horizontal (Eje H)
  // Si baja de 100, está presionado hacia la izquierda.
  // Si sube de 150, está presionado hacia la derecha.
  if (leftJoy.h < 100) {
      sprite.position.x -= velocidad; 
  } else if (leftJoy.h > 150) {
      sprite.position.x += velocidad; 
  }

  // 3. Movimiento Vertical (Eje V)
  // Si baja de 100, está presionado hacia arriba.
  // Si sube de 150, está presionado hacia abajo.
  if (leftJoy.v < 100) {
      sprite.position.y -= velocidad; 
  } else if (leftJoy.v > 150) {
      sprite.position.y += velocidad; 
  }
  
  // 4. Repetir para el joystick derecho (spriteAndaluz)
if (rightJoy.h < 100) {
      spriteAndaluz.position.x -= velocidad; 
  } else if (rightJoy.h > 150) {
      spriteAndaluz.position.x += velocidad; 
  }
  if (rightJoy.v < 100) {
      spriteAndaluz.position.y -= velocidad; 
  } else if (rightJoy.v > 150) {
      spriteAndaluz.position.y += velocidad; 
  }


    auto& renderer = engine->renderer;
  /** Begin frame will clear our screen. */
  
  renderer.beginFrame();

  //engine->renderer.renderer2D.render(gatoSprite);

  /** Render sprite. */
  renderer.renderer2D.render(sprite);
  renderer.renderer2D.render(spriteAndaluz);

  /** End frame will perform vsync. */
  renderer.endFrame();
}

void RacerGame::loadSprite() {
  const auto& screenSettings = engine->renderer.core.getSettings();

  sprite.mode = SpriteMode::MODE_STRETCH;

  /** Let's scale it down */
  sprite.size = Vec2(112.0F, 112.0F);

  /** Set it in screen center */
  sprite.position =
      Vec2(screenSettings.getWidth() / 4.0F - sprite.size.x / 2.0F,
           screenSettings.getHeight() / 4.0F - sprite.size.y / 2.0F);

  TYRA_LOG("Sprite gatocamara created!");
}

void RacerGame::loadAndaluz() {
  auto& renderer = engine->renderer;
  auto& textureRepository = renderer.getTextureRepository();

  // 1. Configurar el Sprite
  spriteAndaluz.mode = SpriteMode::MODE_STRETCH;
  spriteAndaluz.size = Vec2(112.0F, 112.0F);
  
  // Lo ponemos a la derecha del primero (X del primero + ancho + espacio)
  spriteAndaluz.position = Vec2(sprite.position.x + 130.0F, sprite.position.y);
  
  TYRA_LOG("Sprite andalushiancrush created!");

  // 2. Cargar la nueva textura
  auto filepath = FileUtils::fromCwd("gatos/andaluz.png");
  auto* texture = textureRepository.add(filepath);

  // 3. Vincular
  texture->addLink(spriteAndaluz.id);
  
  TYRA_LOG("Texture andalushiancrush loaded!");
}

void RacerGame::loadTexture() {
  /**
   * Renderer has high layer functions,
   * which allows to render:
   * - Sprite (2D)
   * - Mesh (3D)
   *
   * It uses ONLY low layer functions which are in renderer.core
   */
  auto& renderer = engine->renderer;

  /**
   * TextureRepository is a repository of textures.
   * It is a singleton class, with all game textures.
   * We are linking these textures with sprite's (2D) and mesh (3D) materials.
   */
  auto& textureRepository = renderer.getTextureRepository();

  /**
   * Texture is stored in "res" directory.
   * Content of "res" directory is automatically copied into
   * "bin" directory, which contains our final game.
   *
   * File utils automatically add's device prefix to the path,
   * based on current working directory.
   *
   * In PS2 world:
   * - USB has a "mass:" prefix
   * - Our PC in PS2Link has a "host:" prefix
   * - Our PC in PCSX2 has a "host:" prefix
   */
  auto filepath = FileUtils::fromCwd("gatocamara.png");

  /**
   * Tyra supports following PNG formats:
   * 32bpp (RGBA)
   * 24bpp (RGB)
   * 8bpp, palletized (RGBA)
   * 4bpp, palletized (RGBA)
   *
   * 8bpp and 4bpp are the fastest.
   * All of these formats can be easily exported via GIMP.
   */
  auto* texture = textureRepository.add(filepath);

  /** Let's assign this texture to sprite. */
  texture->addLink(sprite.id);

  TYRA_LOG("Texture gatocamara loaded!");
}

}  // namespace Racer