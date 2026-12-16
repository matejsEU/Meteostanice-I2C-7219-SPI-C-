# Učební materiál – meteostanice
## Změny
Makefile: STM8S103F3 místo STM8S208RB, 16 MHz. main.c: původní blikání nahrazeno stavovým automatem. swi2c.c/h a swspi.c/h: původní školní softwarová I2C a SPI. Definice MAX7219 jsou přímo ve swspi.h; samostatný max7219.h a moduly hardwarové SPI byly odstraněny. bme280.c/h: čtení kalibrace a kompenzace. Zapojení je v ZAPOJENI_A_UZEMI.md.
## C a moduly
uint8_t je osmibitové nezáporné číslo, uint32_t 32bitové. int32_t umožňuje zápornou teplotu. static omezuje viditelnost funkcí a proměnných na soubor. Hlavičky deklarují rozhraní; include guard zabraňuje opakovanému vložení. Ukazatel předává adresu výstupní proměnné. Operátory &, |, << a >> slouží k maskování a posunu bitů.
## GPIO a časování
Push-pull aktivně řídí obě úrovně, open-drain pouze nízkou; vysokou zajišťuje pull-up. TIM4 vytváří 1ms tick. Rozdíl milis()-time funguje i při přetečení nezáporného čítače. Hlavní smyčka čeká na měření 50 ms bez delay, měření spouští přibližně každé 2 s. ISR TIM4 zvyšuje časový čítač. Prescaler dělí takt; ARR určuje periodu. PWM mění střídu.
## I2C
PD2 SCL, PD3 SDA. START je sestup SDA při vysokém SCL; STOP je vzestup SDA při vysokém SCL. Osm bitů následuje ACK/NACK. swi2c_init nastaví GPIO, swi2c_write_buf zapíše registr či blok, swi2c_read_buf přečte blok od registru pomocí repeated START. Funkce očekávají 7bitovou adresu posunutou o jeden bit doleva (0x76 → 0xEC, 0x77 → 0xEE). Návratový kód 0 znamená úspěch, nenulový kód chybu. Školní implementace čeká na uvolnění SCL (clock stretching) s omezeným počtem opakování; nepodporuje plnou arbitráž více masterů.
## BME280
bme_init hledá adresu 0x76 nebo 0x77, ověřuje ID 0x60 a čte kalibrační registry. bme_start spouští forced mode. bme_measure čte osm bajtů od F7, sestaví surové hodnoty a aplikuje celočíselnou kompenzaci. Teplota je ve setinách °C, tlak v Pa, vlhkost v setinách procenta. t_fine (f) je mezivýsledek kompenzace teploty používaný i pro tlak a vlhkost.
## SPI a MAX7219
PC5 SCK, PC6 MOSI, PA3 LOAD. SPI mode 0, MSB první. swspi_tx2x8 pošle registr a hodnotu v jednom 16bitovém rámci pomocí GPIO; časování závisí na rychlosti provádění instrukcí, nikoli děličce periferního taktu. LOAD uloží posunutá data do registru. Inicializace v main.c nastaví intenzitu, scan limit, dekódování číslic a normální režim. display_number rozkládá číslo pomocí modulo 10 a dělení 10, nastavuje desetinnou tečku a případné minus. Levý znak C/P/H označuje veličinu. Tlak v Pa zobrazený se dvěma desetinnými místy odpovídá hPa.
## Další školní periferie
ADC převádí analogové napětí na číslo, UART přenáší asynchronní sériová data. LCD HD44780 používá řídicí a datové signály; enkodér dva fázově posunuté signály; motor vyžaduje výkonový spínač a ochranu proti indukčnímu napětí. Tyto periferie nejsou v této verzi implementovány.
## Testování
Ověřit napájení, společnou zem a úrovně logiky. make ihx přeloží program, make flash jej nahraje. Zkontrolovat velikost programu vůči 8 KB flash. Pokud displej nefunguje, ověřit DIN místo DOUT, CS a napětí. Při chybě senzoru ověřit adresu, pull-up a CSB. Překlad SDCC 4.5.0 proběhl úspěšně (7254 B z 8192 B Flash). Fyzický test zatím neproběhl.

## Testovací varianta podle školního projektu MAX7219

Předloha: https://gitlab.com/spseol/mit-no/max7219. Soubory swspi.c a swi2c.c
jsou identické s původními školními soubory (ověřeno také proti dodanému ZIP).
Přesunuty jsou do src/ a jejich hlavičky do inc/, protože Makefile překládá
pouze zdroje v src/. Původní neaktivní kopie v lib/ byly odstraněny.

V hlavičkách je upraveno pouze přiřazení pinů: SPI DIN PC6, CS PA3, CLK PC5;
I2C SCL PD2, SDA PD3. Tak nevzniká konflikt s LED PB5 ani s piny, které nejsou
na STM8S103F3P6 vyvedeny. Fyzické zapojení z předchozí verze zůstává stejné.
Obě sběrnice jsou implementované bit-bangingem (přímé řízení GPIO).

V main.c se nyní volá swspi_init a swspi_tx2x8. Masku 0x80 opakovaně posouváme
doprava, přenášíme bit nejvyššího řádu jako první, a na vzestupné hraně CLK
jej MAX7219 zachytí. Po 16 bitech (adresa a data) stoupne LOAD a hodnota se
uloží do vybraného registru. Makra SWSPI_* jsou z původní školní hlavičky.
DECODE_MODE 0x7f zapíná Code B pro sedm číslic; DIGIT7 používá přímou masku
segmentů C=0x4e, P=0x67, H=0x37, E=0x4f. Bit 7 zapíná tečku; hodnota 15
znamená prázdné místo, 10 minus.

V bme280.c je změněna pouze obsluha komunikace: volání školních funkcí
swi2c_read_buf a swi2c_write_buf se správnou adresou a chybovým kódem.
Před opakovanou inicializací senzoru se sběrnice znovu uvolní pomocí
swi2c_init a swi2c_recover; kalibrace a kompenzace zůstávají beze změny.
V delay.h je pouze alias _delay_us na existující delay_us, protože školní
I2C knihovna používá starší název funkce.

Čekání na měření a přepínání stran displeje nadále využívají milis().
Přenosy SPI a I2C jsou synchronní; samy o sobě nejsou neblokující.
Při nefunkční I2C sběrnici může školní timeout prodloužit jeden průchod
hlavní smyčkou. Překladač SDCC vydává v původní swi2c.c upozornění na
konverzi bitové masky a chybějící návratovou hodnotu v jedné větvi
swi2c_recover; zdrojový soubor záměrně neměníme a výsledek recover se
nevyhodnocuje. Úspěch skutečné komunikace rozhoduje návratový kód read/write.
