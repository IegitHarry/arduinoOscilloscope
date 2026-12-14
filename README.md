# Dwukierunkowy sterownik silnika DC z wyświetlaczem LCD i ograniczeniem prędkości

Sterownik prędkości i kierunku obrotów silnika prądu stałego (DC) oparty na Arduino, zaprojektowany i przetestowany w środowisku Tinkercad. Układ wykorzystuje potencjometr jako wejście analogowe, mostek H **L293D** do dwukierunkowego sterowania PWM oraz wyświetlacz **LCD 16x2 (I2C)** do prezentacji szacowanej prędkości obrotowej (RPM). Zastosowany rezystor ograniczający prąd utrzymuje maksymalną prędkość silnika w zakresie od **-50 RPM do +50 RPM**.

---

## Główne funkcje

* **Dwukierunkowa regulacja prędkości:** Płynna zmiana prędkości i kierunku obrotów silnika od **-50 RPM** (obroty wsteczne) do **+50 RPM** (obroty do przodu) za pomocą jednego potencjometru.
* **Martwa strefa i aktywne hamowanie:** Prędkości z zakresu od `-2 RPM` do `+2 RPM` są automatycznie ustawiane na `0 RPM`, a oba zaciski silnika są zwierane do masy (`GND` / `0V`), co zapobiega bezwładnemu obracaniu się wirnika i pływaniu napięcia.
* **Wyświetlacz LCD bez migotania:** Zastosowanie nieblokującego odliczania czasu `millis()` (odświeżanie co 200 ms) oraz nadpisywania kursora (`lcd.setCursor`) zamiast `lcd.clear()` eliminuje migotanie ekranu.
* **Sprzętowe ograniczenie prędkości:** Rezystor szeregowy na linii zasilania silnika `9V` (`VCC2`) ogranicza prędkość maksymalną do `±50 RPM`, zachowując pełną rozdzielczość PWM (`0–255`).

---

## Komponenty sprzętowe

| Komponent | Ilość | Zastosowanie |
| :--- | :---: | :--- |
| **Arduino Uno R3** | 1 | Główny mikrokontroler |
| **Mostek H L293D** | 1 | Dwukierunkowy sterownik silnika DC |
| **Silnik DC** | 1 | Element wykonawczy (ograniczony do ±50 RPM) |
| **Wyświetlacz LCD 16x2 (I2C)** | 1 | Wyświetlanie szacowanej prędkości RPM |
| **Potencjometr** | 1 | Zadawanie prędkości i kierunku obrotów |
| **Bateria 9V** | 1 | Zewnętrzne źródło zasilania silnika |
| **Rezystor (~18–22 kΩ)** | 1 | Ograniczenie prądu/napięcia silnika do maks. 50 RPM |
| **Oscyloskop** *(opcjonalnie)* | 1 | Pomiar różnicowego sygnału PWM na zaciskach silnika |

---

## Połączenia (Pinout)

### Połączenia Arduino Uno

| Pin Arduino | Połączony z | Funkcja |
| :--- | :--- | :--- |
| **A0** | Środkowe wyprowadzenie potencjometru | Wejście analogowe prędkości/kierunku (`0–1023`) |
| **D7** | L293D Pin 2 (`Input 1`) | Sterowanie kierunkiem mostka H (wejście A) |
| **D8** | L293D Pin 7 (`Input 2`) | Sterowanie kierunkiem mostka H (wejście B) |
| **D9** | L293D Pin 1 (`Enable 1,2`) | Sygnał prędkości PWM (`0–255`) |
| **SDA / SCL** | LCD I2C (`SDA` / `SCL`) | Komunikacja z wyświetlaczem |
| **5V** | L293D Pin 16 (`VCC1`), LCD `VCC`, Potencjometr `+` | Zasilanie części logicznej |
| **GND** | L293D Piny 4 i 5, LCD `GND`, Potencjometr `-`, Bateria 9V `-` | Wspólna masa układu |

### Połączenia mostka H L293D i zasilania

* **Pin 3 (`Output 1`) oraz Pin 6 (`Output 2`):** Podłączone bezpośrednio do zacisków silnika DC (oraz do sond `+` i `-` oscyloskopu w celu pomiaru różnicowego).
* **Pin 8 (`VCC2`):** Podłączony do **bieguna dodatniego (`+`) baterii 9V** przez rezystor ograniczający prędkość.

---

## Zasada działania

1. **Mapowanie wejścia:** Funkcja `analogRead(A0)` przelicza odczyt z potencjometru (`0–1023`) na wartość procentową prędkości (`-100` do `100`) oraz szacowaną prędkość obrotową (`-50` do `50` RPM).
2. **Martwa strefa i hamowanie:** Gdy `abs(estimatedRPM) <= 2`, zmienne `motorSpeed` oraz `estimatedRPM` przyjmują wartość `0`. Piny `7` oraz `8` przechodzą w stan niski (`LOW`), a pin `9` (`Enable`) jest utrzymywany w stanie wysokim (`HIGH`), co aktywnie hamuje silnik i wymusza `0V` na jego zaciskach.
3. **Kierunek i sygnał PWM:**
   * **Obroty do przodu (`motorSpeed > 0`):** `D8 = HIGH`, `D7 = LOW`, `analogWrite(9, pwmValue)`
   * **Obroty wsteczne (`motorSpeed < 0`):** `D8 = LOW`, `D7 = HIGH`, `analogWrite(9, pwmValue)`
4. **Odświeżanie ekranu:** Co `200 ms` wyświetlacz LCD nadpisuje pierwszy wiersz aktualną wartością RPM uzupełnioną spacjami w celu wyczyszczenia poprzednich cyfr.

---

## Zależności

* [Adafruit_LiquidCrystal](https://github.com) — Biblioteka do obsługi wyświetlacza LCD 16x2 przez magistralę I2C.

---

## Uruchomienie

1. Złóż układ zgodnie z powyższą tabelą połączeń (lub otwórz projekt w **Tinkercad Circuits**).
2. Zainstaluj bibliotekę **Adafruit LiquidCrystal** w Arduino IDE (w przypadku uruchamiania na fizycznym sprzęcie).
3. Wgraj kod programu (`.ino`) na płytkę Arduino Uno.
4. Obracaj potencjometrem w lewo lub w prawo, aby płynnie regulować prędkość silnika w zakresie od **-50 RPM** do **+50 RPM**.
