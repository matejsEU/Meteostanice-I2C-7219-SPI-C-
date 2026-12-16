# Zapojení meteostanice STM8S103F3P6
| Součástka | Signál | STM8 |
|---|---|---|
| BME280 | SCL | PD2 |
| BME280 | SDA | PD3 |
| MAX7219 | CLK | PC5 |
| MAX7219 | DIN | PC6 |
| MAX7219 | CS/LOAD | PA3 |
| LED na desce | LED | PB5 |
 
Všechny země propojit. MAX7219 napájet 5 V, BME280 3,3 V (ověřit konkrétní modul). Při 5V STM8 použít obousměrný převodník I2C 5/3,3 V a pull-up rezistory přibližně 4,7 kΩ na obou stranách, pokud nejsou na modulu. CSB BME280 na 3,3 V, SDO na GND pro 0x76. Při 3,3V STM8 použít pro MAX7219 převodník logiky typu AHCT napájený 5 V. U MAX7219 zajistit 100 nF a 10 µF mezi VCC a GND. Nepřipojovat 5 V přímo na holý BME280. ST-Link: SWIM PD1, GND, případně NRST a referenční napětí podle programátoru. Nepoužívat dva nezávislé zdroje na stejné napájecí větvi.
 
Nejdříve ověřit napětí multimetrem, potom připojit senzor a displej. Kód očekává osmimístný sedmisegmentový MAX7219, nikoli LED matici. Překlad: make ihx; nahrání: make flash. Překlad testovací varianty pomocí SDCC 4.5.0 prošel, fyzické zapojení zatím není ověřeno.

## Softwarové sběrnice a programování STVP
Zapojení se nemění. Školní swspi.c používá běžné GPIO výstupy PushPull (PC5/PC6/PA3) a neposílá data přes hardwarovou SPI periferii. Školní swi2c.c používá výstupy OpenDrain (PD2/PD3). Piny jsou nastaveny ve swspi.h a swi2c.h. V Linuxu ve VirtualBoxu spusť make clean a make ihx. Zkopíruj out.ihx jako meteostanice.hex do sdílené složky (Intel HEX). Uvolni ST-Link z USB passthrough VirtualBoxu. Ve Windows STVP nastav ST-LINK, USB, SWIM, STM8S103F3. V PROGRAM MEMORY otevři HEX, použij Program > Current tab a Verify > Current tab. Neměň option bytes. SWIM na PD1, reset na NRST, společná zem; napájení podle konkrétního programátoru, nepropojovat dva zdroje. Před zapojením periferií vypni napájení. Výsledný Intel HEX má při testu SDCC 4.5.0 velikost 7254 B (z 8192 B Flash). Fyzický test s konkrétním senzorem a displejem ještě neproběhl.
