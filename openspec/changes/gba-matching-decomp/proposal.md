## Why

El port a PS2 (`D:\mvdk-ps2`) juega con física y comportamientos inventados a ojo. Daniel quiere el comportamiento
real del juego, sacado de una decompilación **propia** de su ROM de GBA (sin usar otros decomps de MvDK). Una
decompilación *matching* (C que compila con agbcc a la ROM idéntica byte a byte) es la única forma de demostrar que
el C es el juego y no una aproximación.

## What Changes

- Repo `D:\mvdk-gba` con build reproducible: `make` arma `mvdk.gba` y lo compara con el md5 de la ROM del usuario
  (`ceda12928a686878795def3b413ccfc2`). La ROM y todo lo extraído de ella quedan fuera de git.
- Desensamblador/separador propio: código ARM/Thumb a ensamblador reensamblable, datos como binario extraído en el
  build; símbolos en un archivo de texto propio.
- Decompilación a C función por función, con verificación automática (compilar y comparar contra la ROM) y un
  marcador de progreso (funciones y bytes en C).
- Orden por utilidad: primero el movimiento de Mario y los enemigos (los consume el port a PS2), luego el resto.
- Formas de acelerar (ver design.md): verificación automática en bucle, agentes en paralelo, borradores de C con
  un decompilador genérico, búsqueda automática de variantes que casen, identificación de bibliotecas del SDK,
  trazas del emulador para hallar código y prioridades.

## Capabilities

### New Capabilities
- `matching-build`: la ROM se reconstruye idéntica desde el repo en cualquier punto (md5) y el repo nunca contiene
  datos de la ROM.
- `disassembly`: separación propia de código y datos, ensamblador reensamblable, símbolos.
- `decompilation`: C por función verificado contra la ROM, con progreso medible y orden por prioridad.
- `port-handoff`: lo decompilado de Mario y los enemigos se documenta (constantes, estructuras, máquinas de estado)
  para que mvdk-ps2 lo use.

### Modified Capabilities
<!-- ninguna: repo nuevo -->

## Impact

- Repo nuevo `D:\mvdk-gba`; builds en WSL (`/root/mvdk-gba-build`) con GNU binutils (arm-none-eabi), agbcc (el
  compilador GCC 2.95 para GBA, herramienta genérica) y capstone (decodificación de instrucciones).
- `D:\mvdk-ps2` cambia después: `engine/src/game.c` reemplaza su física "a ojo" por la del decomp.
- Coste: estimado (no medido aún) ~1,700–2,000 funciones en los primeros ~512 KB de la ROM; el resto (~15 MB) son
  datos. Meses de trabajo si se hace a mano; el plan apunta a recortarlo con automatización.
