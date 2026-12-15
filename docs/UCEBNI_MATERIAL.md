# Učební materiál – meteostanice
## Změny
Makefile: STM8S103F3 místo STM8S208RB, 16 MHz. main.c: původní blikání nahrazeno stavovým automatem. swi2c.c/h: softwarová I2C; hwspi.c/h: hardwarová SPI; max7219.h: původní školní definice přesunuté z lib do inc. bme280.c/h: čtení kalibrace a kompenzace. Zapojení je v ZAPOJENI_A_UZEMI.md.
## C a moduly
uint8_t je osmibitové nezáporné číslo, uint32_t 32bitové. int32_t umožňuje zápornou teplotu. static omezuje viditelnost funkcí a proměnných na soubor. Hlavičky deklarují rozhraní; include guard zabraňuje opakovanému vložení. Ukazatel předává adresu výstupní proměnné. Operátory &, |, << a >> slouží k maskování a posunu bitů.
## GPIO a časování
Push-pull aktivně řídí obě úrovně, open-drain pouze nízkou; vysokou zajišťuje pull-up. TIM4 vytváří 1ms tick. Rozdíl milis()-time funguje i při přetečení nezáporného čítače. Hlavní smyčka čeká na měření 50 ms bez delay, měření spouští přibližně každé 2 s. ISR TIM4 zvyšuje časový čítač. Prescaler dělí takt; ARR určuje periodu. PWM mění střídu.
## I2C
PD2 SCL, PD3 SDA. START je sestup SDA při vysokém SCL; STOP je vzestup SDA při vysokém SCL. Osm bitů následuje ACK/NACK. swi2c_init nastaví GPIO, swi2c_write_reg zapíše registr, swi2c_read_regs čte blok registrů pomocí repeated START. Implementace nepodporuje clock stretching ani arbitráž více masterů.
## BME280
bme_init hledá adresu 0x76 nebo 0x77, ověřuje ID 0x60 a čte kalibrační registry. bme_start spouští forced mode. bme_measure čte osm bajtů od F7, sestaví surové hodnoty a aplikuje celočíselnou kompenzaci. Teplota je ve setinách °C, tlak v Pa, vlhkost v setinách procenta. t_fine (f) je mezivýsledek kompenzace teploty používaný i pro tlak a vlhkost.
## SPI a MAX7219
PC5 SCK, PC6 MOSI, PA3 LOAD. SPI mode 0, MSB první, 1 MHz. spi_byte přenese bajt, hwspi_tx2x8 pošle registr a hodnotu v jednom 16bitovém rámci. LOAD uloží posunutá data do registru. Inicializace v main.c nastaví intenzitu, scan limit, dekódování číslic a normální režim. display_number rozkládá číslo pomocí modulo 10 a dělení 10, nastavuje desetinnou tečku a případné minus. Levý znak C/P/H označuje veličinu. Tlak v Pa zobrazený se dvěma desetinnými místy odpovídá hPa.
## Další školní periferie
ADC převádí analogové napětí na číslo, UART přenáší asynchronní sériová data. LCD HD44780 používá řídicí a datové signály; enkodér dva fázově posunuté signály; motor vyžaduje výkonový spínač a ochranu proti indukčnímu napětí. Tyto periferie nejsou v této verzi implementovány.
## Testování
Ověřit napájení, společnou zem a úrovně logiky. make ihx přeloží program, make flash jej nahraje. Zkontrolovat velikost programu vůči 8 KB flash. Pokud displej nefunguje, ověřit DIN místo DOUT, CS a napětí. Při chybě senzoru ověřit adresu, pull-up a CSB. Překlad ani fyzický test zatím neproběhly.

## Refactoring podle školního projektu MAX7219
Předloha: https://gitlab.com/spseol/mit-no/max7219 (dodaný ZIP). Původní max7219.h byl přesunut beze změny. Školní swspi_tx2x8 nahrazuje hwspi_tx2x8: dvě osmibitová data se přenesou při nízkém LOAD; po dokončení se LOAD nastaví vysoko. SPI_GetFlagStatus kontroluje TXE, RXNE a BSY; SPI_SendData a SPI_ReceiveData obsluhují datový registr. SPI běží na 16 MHz / 16 = 1 MHz. DECODE_MODE 0x7f zapíná Code B pro sedm číslic; DIGIT7 používá přímou masku segmentů C=0x4e, P=0x67, H=0x37, E=0x4f. Bit 7 zapíná tečku. Číslo 15 znamená prázdné místo, 10 minus. Jas 1 odpovídá školnímu příkladu. BME280 načítá kalibraci jednou při úspěšné inicializaci a znovu po chybě. Měření začíná ihned a opakuje se po 2000 ms; výsledek se čte po 50 ms. weather_bus.c/h odstraněny. Makefile a piny beze změny. I2C zůstává softwarová; původní školní lib/swi2c není přeložen, protože používá jiné piny a rozhraní. Nový refactoring zatím nebyl přeložen ani fyzicky otestován.
