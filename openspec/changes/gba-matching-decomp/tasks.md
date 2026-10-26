## 0. Línea base idéntica

- [x] 0.1 `tools/build.sh`: sincroniza el repo al disco de WSL y corre `make`; verifica el md5 de `baserom.gba` antes de nada
- [x] 0.2 `rom.s` con la ROM como `.incbin` por rangos + linker script (ROM 0x08000000) + `make` que compara md5
- [x] 0.3 Gate: `make` imprime `mvdk.gba: OK` (md5 `ceda12928a686878795def3b413ccfc2`) y `git ls-files` no contiene datos de la ROM

## 1. Desensamblador propio

- [x] 1.1 `tools/disasm.py` (capstone + recorrido): entrada del cartucho, vectores, `BL`/`B`/`BX`, pools de literales, tablas de saltos; ARM y Thumb
- [x] 1.2 `symbols.txt` (dirección, nombre, tamaño, tipo) generado y leído por el build
- [x] 1.3 Emitir cada función como `.s` reensamblable; el resto sigue `.incbin`
- [x] 1.4 (A6) Traza de mGBA jugando 1-1: direcciones ejecutadas; comparar con lo hallado por 1.1 y cubrir lo que falte
- [x] 1.5 Gate: ROM idéntica con todo el código como ensamblador; reporte de funciones (ARM/Thumb) y bytes de código vs datos

## 2. Herramientas de decompilación

- [x] 2.1 agbcc compilado en WSL; determinar flags casando 5–10 funciones pequeñas a mano
- [x] 2.2 (A1) `tools/check.py <func>`: compila su C, compara con la ROM, muestra la primera diferencia
- [x] 2.3 `tools/progress.py`: funciones y bytes casados, total y por grupo (player, enemies, level, ui, sound, lib)
- [x] 2.4 (A3) Borrador de C con Ghidra headless por función (`tools/draft.py <func>`)
- [x] 2.5 (A4) Permutador de variantes de C sobre `check.py`
- [x] 2.6 (A5) Firmas de libgcc/BIOS/libc: marcar y casar esas funciones
- [x] 2.7 Gate: 50 funciones casadas; promedio medido de minutos por función → recalcular el plan

## 3. Grupo player (Mario)

- [x] 3.1 (A6) Ubicar con trazas las funciones que escriben posición/velocidad de Mario en RAM; asignarlas al grupo player
- [x] 3.2 (A8) Inferir el struct de Mario desde sus offsets
- [x] 3.3 (A2) Decompilar el grupo con agentes en paralelo; cada resultado pasa `check.py`
- [x] 3.4 `docs/player.md`: constantes con dirección y unidades, máquina de estados
- [x] 3.5 Gate: grupo player 100 % casado; mvdk-ps2 usa sus valores

## 4. Enemigos y objetos

- [x] 4.1 Ubicar la tabla de actores y sus funciones de actualización; un subgrupo por enemigo (`docs/enemies.md`: no hay
  función de actualización por enemigo; grupos `actions` y `obj_NN` en `groups.txt`)
- [ ] 4.1b Las 78 funciones de chequeo exclusivas de Mario (0x0803F4B0–0x0804ADB8) que faltaron en la fase 3
- [x] 4.2 (A2) Decompilar por enemigo, por orden de aparición en los mundos (29 lotes en orden de ROM; quedan casi-casadas en `src/nonmatching/`)
- [x] 4.3 `docs/enemies.md` por enemigo: estados, transiciones, velocidades, temporizadores
- [ ] 4.4 Gate: todos los enemigos casados

## 5. El resto

- [ ] 5.1 Lógica de nivel (llave, puerta, Mini-Marios, regalos, interruptores), jefes DK
- [ ] 5.2 Menús, guardado (flash), e-Reader, minijuegos
- [ ] 5.3 Sonido (m4a), con la decompilación pública de otros juegos como referencia
- [ ] 5.4 Gate: 100 % de funciones casadas; `progress.py` en 100 %

## 6. Port (después del decomp)

Daniel (2026-10-25): primero el decomp; mvdk-ps2 no se toca hasta terminarlo.

- [ ] 6.1 mvdk-ps2 toma de `src/` el comportamiento de Mario (salir del pino, salto hacia atrás, resortes, rebotes, escalera) y quita lo estimado
- [ ] 6.2 mvdk-ps2 reemplaza enemigos, objetos y lógica de nivel por los del decomp
