// SPI Slave Örneği: Arduino Nano'dan Master'a Düzenli Veri Gönderme
// (Master sorguladığında güncel sayaç değeri gönderir)
// Kaynak: Standart SPI kütüphanesi ve örnekler uyarlaması

#include <SPI.h>

#define LED_PIN 7    // LED kontrolü için (opsiyonel)
volatile boolean received = false;
volatile byte receivedData = 0;
byte dataToSend = 0;  // Master'a göndereceğimiz veri
unsigned int counter = 0;  // Düzenli güncellenen sayaç (örneğin sensör verisi)

void setup() {
  Serial.begin(115200);  // Hata ayıklama için Serial
  pinMode(LED_PIN, OUTPUT);  // LED pini çıkış
  pinMode(MISO, OUTPUT);     // MISO çıkış (veri göndermek için)
  
  // SPI slave modu ayarla
  SPCR |= _BV(SPE);          // SPI'yi slave olarak etkinleştir
  SPI.attachInterrupt();     // SPI interrupt'ı etkinleştir
  
  Serial.println("SPI Slave hazır!");
}

ISR(SPI_STC_vect) {  // SPI interrupt rutini (master veri gönderdiğinde tetiklenir)
  receivedData = SPDR;       // Master'dan gelen veriyi oku
  received = true;           // Bayrak set et
  SPDR = dataToSend;         // Bir sonraki transfer için göndereceğimiz veriyi yükle
}

void loop() {
  // Düzenli veri güncelleme (her saniye sayaç artır, buraya sensör oku ekleyebilirsiniz)
  counter++;
  if (counter > 255) counter = 0;  // Byte sınırı için (0-255)
  dataToSend = (byte)counter;      // Göndereceğimiz veriyi güncelle
  Serial.print("Güncel veri: ");   // Hata ayıklama
  Serial.println(dataToSend);
  delay(1000);                     // Her saniye güncelle (düzenli "basma" simülasyonu)
  
  if (received) {  // Master'dan veri geldiğinde işleme
    received = false;
    if (receivedData == 1) {
      digitalWrite(LED_PIN, HIGH);  // Master 1 gönderdiğinde LED yak
      Serial.println("LED ON");
    } else {
      digitalWrite(LED_PIN, LOW);   // Master 0 gönderdiğinde LED söndür
      Serial.println("LED OFF");
    }
    // Veri gönderme zaten interrupt'ta yapıldı
  }
}