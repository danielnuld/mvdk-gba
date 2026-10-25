/* GBATEK "GBA Memory Map": cartridge ROM at 0x08000000 */
SECTIONS
{
    . = 0x08000000;
    .rom : { *(.rom) }
}
