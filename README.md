# 🏷️ LECTOR DE CONTINGUT RFID (ESP32)

Aquest projecte implementa un sistema ràpid per llegir i mostrar el contingut de les targetes o clauers RFID (MIFARE) utilitzant un mòdul MFRC522 i un ESP32.

Està dissenyat específicament per escanejar ràpidament targetes i mostrar les dades emmagatzemades en els blocs en dos formats: Hexadecimal i ASCII, fent-lo ideal per a la depuració i l'exploració del contingut de targetes NFC/RFID.

---

## ⚙️ Connexions SPI

Configura els pins SPI de la següent manera per al mòdul MFRC522:

| Senyal MFRC522 | Pin ESP32 |
|----------------|-----------|
| RST (Reset)    | 7         |
| SDA / SS       | 39        |
| MOSI           | 35        |
| MISO           | 37        |
| SCK            | 36        |

*(També s'utilitzen els pins 3.3V i GND corresponents).*

---

## 🚀 Inicialització i Ús

1. Obre el codi amb l'IDE d'Arduino.
2. Connecta el teu mòdul RFID a l'ESP32 seguint l'esquema de pins.
3. Carrega el codi a la teva placa.
4. Obre el Monitor Sèrie de l'IDE d'Arduino.
5. Configura la velocitat a **115200 bauds**.

En obrir-se el monitor sèrie, veuràs el missatge:
```text
=================================
   LECTOR DE CONTINGUT RFID
=================================
✅ Modul RFID llest
   Acosta una targeta al lector
=================================
```

Simplement apropa qualsevol targeta o clauer MIFARE al lector. L'ESP32 la detectarà automàticament i bolcarà les dades per pantalla sense necessitat d'introduir cap comanda.

---

## 💻 Sortida de Dades (Què veuràs?)

Un cop detectada una targeta, el sistema et mostrarà:

1. **UID de la targeta:** L'identificador únic i de fàbrica (ex: `04:A2:F5:2A`).
2. **Tipus de targeta:** El model detectat per la llibreria (ex: `MIFARE 1K`).
3. **Bolcat de Memòria (Dump):** Es mostren els primers 16 blocs de memòria amb dades de la següent forma:
    - Primerament en **Hexadecimal** (bloc per bloc, 16 bytes).
    - Tot seguit, traduït a text **ASCII** per veure si hi ha text amagat (ex: `Hola Mon`). Si un caràcter no és imprimible, es mostra un punt (`.`).

*Exemple de sortida del bolcat:*
`Bloc 01: 48 6F 6C 61  20 4D 6F 6E  21 20 20 20  20 20 20 20 | Hola Mon!.......`

---

## 🧠 Funcionament Tècnic del Codi

Aquest lector conté filtres avançats per mostrar la memòria d'una manera neta i sense errors innecessaris per pantalla:

- **Salt de blocs protegits:** El codi omet directament la lectura dels blocs que acaben en 3 (`3, 7, 11, 15...`). Aquests blocs s'anomenen "Sector Trailers" dins l'estàndard MIFARE, guarden les claus de seguretat A i B de cada sector i llegir-los directament sol fallar. Al saltar-los, el bolcat d'informació és ràpid i lliure d'errors de lectura.
- **Límit de sectors:** Està limitat als primers 16 blocs de lectura, abastant els primers 4 sectors de la targeta. Suficient per on normalment s'emmagatzema el text per l'usuari.
- **Visualització neta:** Si un bloc de dades no es pot llegir per qüestió d'autenticació o encriptació, aquest simplement no es mostra per pantalla (evitant els molestos missatges d'"Error de lectura").

---

## 🛠️ Requisits

- ESP32
- Lector RFID MFRC522 i targetes/clauers compatibles (MIFARE Classic 1K).
- Llibreries:
  - `SPI.h` (Nativa d'Arduino/ESP32)
  - `MFRC522.h` (Instal·lable des del Gestor de Llibreries de l'IDE de Miguel Balboa).

---

## 👨‍💻 Autor
Eina d'exploració de blocs per al mòdul RFID MFRC522 dissenyada per mostrar dades brutes en Hexadecimal i text net ASCII.
