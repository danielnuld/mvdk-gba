## 0. Línea base idéntica

- [ ] 0.1 `tools/build.sh`: sincroniza el repo al disco de WSL y corre `make`; verifica el md5 de `baserom.gba` antes de nada
- [ ] 0.2 `rom.s` con la ROM como `.incbin` por rangos + linker script (ROM 0x08000000) + `make` que compara md5
- [ ] 0.3 Gate: `make` imprime `mvdk.gba: OK` (md5 `ceda12928a686878795def3b413ccfc2`) y `git ls-files` no contiene datos de la ROM

## 1. Desensamblador propio

- [ ] 1.1 `tools/disasm.py` (capstone + recorrido): entrada del cartucho, vectores, `BL`/`B`/`BX`, pools de literales, tablas de saltos; ARM y Thumb
- [ ] 1.2 `symbols.txt` (dirección, nombre, tamaño, tipo) generado y leído por el build
- [ ] 1.3 Emitir cada función como `.s` reensamblable; el resto sigue `.incbin`
- [ ] 1.4 (A6) Traza de mGBA jugando 1-1: direcciones ejecutadas; comparar con lo hallado por 1.1 y cubrir lo que falte
- [ ] 1.5 Gate: ROM idéntica con todo el código como ensamblador; reporte de funciones (ARM/Thumb) y bytes de código vs datos

## 2. Herramientas de decompilación

- [ ] 2.1 agbcc compilado en WSL; determinar flags casando 5–10 funciones pequeñas a mano
- [ ] 2.2 (A1) `tools/check.py <func>`: compila su C, compara con la ROM, muestra la primera diferencia
- [ ] 2.3 `tools/progress.py`: funciones y bytes casados, total y por grupo (player, enemies, level, ui, sound, lib)
- [ ] 2.4 (A3) Borrador de C con Ghidra headless por función (`tools/draft.py <func>`)
- [ ] 2.5 (A4) Permutador de variantes de C sobre `check.py`
- [ ] 2.6 (A5) Firmas de libgcc/BIOS/libc: marcar y casar esas funciones
- [ ] 2.7 Gate: 50 funciones casadas; promedio medido de minutos por función → recalcular el plan

## 3. Grupo player (Mario)

- [ ] 3.1 (A6) Ubicar con trazas las funciones que escriben posición/velocidad de Mario en RAM; asignarlas al grupo player
- [ ] 3.2 (A8) Inferir el struct de Mario desde sus offsets
- [ ] 3.3 (A2) Decompilar el grupo con agentes en paralelo; cada resultado pasa `check.py`
- [ ] 3.4 `docs/player.md`: constantes con dirección y unidades, máquina de estados
- [ ] 3.5 Gate: grupo player 100 % casado (o `NONMATCHING` verificado si se acuerda A7); mvdk-ps2 usa sus valores

## 4. Enemigos y objetos

- [ ] 4.1 Ubicar la tabla de actores y sus funciones de actualización; un subgrupo por enemigo
- [ ] 4.2 (A2) Decompilar por enemigo, por orden de aparición en los mundos
- [ ] 4.3 `docs/enemies.md` por enemigo: estados, transiciones, velocidades, temporizadores
- [ ] 4.4 Gate: todos los enemigos casados; mvdk-ps2 reemplaza sus comportamientos aproximados

## 5. El resto

- [ ] 5.1 Lógica de nivel (llave, puerta, Mini-Marios, regalos, interruptores), jefes DK
- [ ] 5.2 Menús, guardado (flash), e-Reader, minijuegos
- [ ] 5.3 Sonido (m4a) según la decisión abierta en design.md
- [ ] 5.4 Gate: 100 % de funciones casadas; `progress.py` en 100 %
