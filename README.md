Meteostanice projekt
===========================

Účel/Zadání/Funkce
-----------------------

I2C + 7segment.

Pomocí senzoru BME280 obdržíme data o teplotě které následně přes mikroprocesor STM8S103F3P6 zobrazím na 7 segmentovém displeji MAX7219. Použijeme obě komunikační sběrnice - SPI a I2C bus. Zrealizováno na nepájivém poli.

Testovací varianta – softwarová SPI a I2C
-----------------------

Obě sběrnice používají původní knihovny ze [školního projektu MAX7219](https://gitlab.com/spseol/mit-no/max7219).
Soubory `src/swspi.c` a `src/swi2c.c` jsou převzaty beze změny;
v hlavičkách `inc/swspi.h` a `inc/swi2c.h` jsou pouze nastaveny
piny pro STM8S103F3P6. `inc/delay.h` zachovává kompatibilitu staršího
názvu `_delay_us` s aktuální funkcí `delay_us`. U BME280 je rozhraní
přizpůsobeno školní knihovně I2C (adresa posunutá doleva o jeden bit,
návratová hodnota 0 = úspěch).

Zapojení zůstává stejné: PC5 CLK, PC6 DIN, PA3 LOAD, PD2 SCL, PD3 SDA.
Podrobnosti v [návodu k zapojení a STVP](docs/ZAPOJENI_A_UZEMI.md).

Překlad: `make clean && make ihx` (SDCC + SPL).
Výstup: `out.ihx`. Test SDCC 4.5.0: 7254 B z 8192 B Flash.
Fyzické zapojení zatím neověřeno.

Schéma zapojení
-----------------------
to be added

Popis funkce
-----------------------

Pomocí senzoru BME280 obdržíme data o teplotě které následně přes mikroprocesor STM8S103F3P6 zobrazím na 7 segmentovém displeji MAX7219.


Zhodnocení
-----------------------

to be added

Svou práci bych ohodnotil chvalitebně, protože jsem nepracoval úplně samostatně,
ale vše jsem implementoval a prozkoumal.

Svou práci bych ohodnotil výborně. Nepracoval jsem sice samostatně,
ale nakonec jsem hotový projekt smazal a vytvořil ho celý znovu sám.
