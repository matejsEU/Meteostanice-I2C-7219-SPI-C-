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
 
Nejdříve ověřit napětí multimetrem, potom připojit senzor a displej. Kód očekává osmimístný sedmisegmentový MAX7219, nikoli LED matici. Překlad: make ihx; nahrání: make flash. Kompilace a fyzické zapojení dosud neověřeny.
