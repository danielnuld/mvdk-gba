## Context

- ROM: *Mario vs. Donkey Kong* (USA/Australia), 16 MB, md5 `ceda12928a686878795def3b413ccfc2`, game code `BM5E`.
- Medido: el código está en los primeros ~512 KB (≈1,700 prólogos Thumb `push {…, lr}` en 0x08000000–0x08080000);
  el resto (~15 MB) son datos (gráficos, niveles, sonido). Estimado, a confirmar en la fase 1: 1,700–2,000
  funciones, casi todas Thumb compiladas con agbcc (GCC 2.95), algunas ARM (sonido, interrupciones, BIOS).
- Restricción: nada de otros decomps de MvDK. Sí herramientas genéricas: binutils, agbcc, capstone, y la
  documentación pública del hardware (GBATEK).
- Costo base si todo fuera a mano: ~20 min de promedio por función (estimado) ≈ 600–700 h solo de decompilar.

## Medido en la fase 2 (2026-10-24)

- agbcc con `-mthumb-interwork -O2 -fhex-asm` casa (old_agbcc también: aún no hay función que los distinga).
- 1,830 funciones (1,773 del juego + 57 de libgcc/libc halladas por bytes); 54 del juego casadas en C.
- Tiempo por función, medido: ≤ 20 bytes ~8 s (46 funciones en 6 min); 110 bytes con lógica 80 s al primer intento;
  250 bytes (dos bucles, dos llamadas, 7 argumentos) > 8 min sin casar: la lógica sale rápido, la asignación de
  registros es la que cuesta. El permutador no la resolvió en 5 min (su mejor puntaje metía un `return` temprano).
- Proyección (estimado sobre la distribución real de tamaños): ≤ 50 B 355 funciones ~1 h; 51–200 B 745 ~20–37 h;
  201–500 B 442 ~110–220 h; 501–1000 B 161 ~160 h; > 1000 B 70 ~210 h → ~500–600 h en serie. Con agentes en
  paralelo (A2) el tiempo de reloj podría bajar a ~60–120 h (estimado, sin medir aún).

## Goals / Non-Goals

**Goals:**
- ROM idéntica desde el primer commit y en todos los siguientes.
- C verificado byte a byte, función por función, con progreso medible.
- El movimiento de Mario y los enemigos primero, documentados para el port.
- Bajar el costo por función con automatización.

**Non-Goals:**
- Nombres "bonitos" en todo: se nombra lo que se entiende; el resto queda `sub_<addr>`.
- Extraer los datos a formatos editables (PNG, JSON) salvo donde un sistema decompilado lo necesite.
- Un port nativo a PC del juego de GBA.

## Decisions

1. **Línea base = la ROM entera como datos.** Fase 0: un `.s` que hace `.incbin` por rangos desde `baserom.gba`, un
   linker script con la ROM en 0x08000000 y la RAM (EWRAM 0x02000000, IWRAM 0x03000000, GBATEK "Memory Map").
   Cada paso posterior reemplaza un rango de datos por código o C y el md5 debe seguir igual. *Alternativa:*
   desensamblar todo de golpe → muchos errores antes del primer build verde.
2. **Desensamblador propio con capstone + recorrido del flujo.** capstone solo decodifica instrucciones; el análisis
   (seguir `BL`, ramas, `BX` a ARM/Thumb, tablas de saltos, pools de literales con punteros a código) es nuestro.
   Se arranca desde la entrada del cartucho y los vectores de interrupción. *Alternativas:* Ghidra o IDA como
   separador (más pesados, y su salida no se reensambla tal cual).
3. **Un archivo de símbolos (`symbols.txt`, `dirección nombre tamaño tipo`)** que leen el desensamblador y el build.
4. **agbcc con los flags del juego.** Se determinan probando las primeras funciones pequeñas (`-O2`,
   `-mthumb-interwork`, etc.) hasta que casen.
5. **Unidad de trabajo = una función.** Cada función decompilada vive en `src/` con su C; las no decompiladas siguen
   como `asm/` dentro de la misma unidad de compilación. `NONMATCHING` permite tener C equivalente sin romper el md5.

### Formas de acelerar (las propuestas)

| # | Idea | Qué ahorra | Costo de montarla |
|---|------|-----------|-------------------|
| A1 | **Verificador automático** (`tools/check.py`): compila una función y la compara contra la ROM en segundos | cada intento pasa de minutos a segundos; todo lo demás depende de esto | 1 día |
| A2 | **Agentes en paralelo**: varios agentes decompilando funciones distintas a la vez, cada uno con A1 como juez, yo reviso y fusiono | ×5–10 en throughput (estimado), limitado por tokens | 1 día (flujo) |
| A3 | **Borrador de C con un decompilador genérico** (Ghidra headless, gratuito) para cada función; se corrige hasta casar | el 60–80 % del C "obvio" sale solo (estimado) | 1–2 días (instalar Java + Ghidra, script) |
| A4 | **Permutador**: prueba variantes del C automáticamente (orden de operaciones, temporales, tipos) cuando solo difieren registros | las últimas diferencias, que son lo más lento a mano | 1 día |
| A5 | **Bibliotecas por firma**: libgcc (división, etc.), BIOS calls y libc salen de fuentes públicas de GCC/newlib; se reconocen por bytes | ~5–15 % del código sin pensar (estimado) | 1–2 días |
| A6 | **Trazas del emulador** (mGBA con script): qué direcciones se ejecutan de verdad (código exacto para el separador) y qué funciones escriben la posición de Mario en RAM (encontrar el grupo "player" sin buscar a ciegas) | semanas de exploración | 1–2 días |
| A7 | **Equivalente primero en los grupos prioritarios**: C `NONMATCHING` verificado contra el emulador para que el port lo use ya; el match exacto después | el port no espera al 100 % | — |
| A8 | **Structs inferidos**: juntar todos los offsets que las funciones usan desde un mismo puntero (p. ej. Mario) y generar el `struct` | tipado de los sistemas grandes | 1 día |

Recomendado: A1 + A6 + A3 + A2 desde el principio (son los multiplicadores grandes), A4 y A5 en cuanto aparezcan
funciones que lo pidan, A8 al llegar a Mario. A7 descartada (abajo).

### Decidido (Daniel, 2026-10-24)
- **Motor de sonido (m4a/"Sappy")**: biblioteca del SDK que comparten muchos juegos de GBA; se puede usar como
  referencia su decompilación pública en proyectos de *otros* juegos (no de MvDK).
- **A7 descartada**: el port a PS2 espera a que el grupo player (y cada enemigo) esté casado byte a byte.

## Risks / Trade-offs

- [Flags de agbcc o versión equivocada → nada casa] → resolverlo con 5–10 funciones pequeñas antes de escalar.
- [Datos tomados como código o al revés] → A6 (trazas) confirma el código ejecutado; el md5 atrapa errores de
  reensamblado.
- [Agentes en paralelo producen C correcto pero ilegible] → A1 obliga al match; reviso nombres y estructuras al
  fusionar.
- [Tokens: A2 consume mucho] → lotes acotados por grupo, empezando por el grupo "player".
- [El SD (D:) es lento para compilar miles de veces] → build y verificaciones en el disco de WSL, el repo en D:.
- Estimaciones de tiempo sin medir: se recalculan tras la fase 2 con el promedio real por función.

## Open Questions

- Ninguna abierta (ver "Decidido").
