#include "engine.hpp"
#include "racer_game.hpp"

int main() {
  Tyra::EngineOptions options;

  options.loadUsbDriver = true; // Ahora sí activamos el driver
  options.writeLogsToFile = true;

  // ¡ESTE ES EL CAMBIO CLAVE! 
  // Le pasamos 'options' al motor para que sepa que tiene que prender el USB
  Tyra::Engine engine(options); 

  Racer::RacerGame game(&engine);
  engine.run(&game);
  
  return 0;
}