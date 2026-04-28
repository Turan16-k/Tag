#include <SPI.h>
#include <MFRC522.h>
#include <NfcAdapter.h>

// Pin tanimlamalari
#define SS_PIN 10
#define RST_PIN 9

MFRC522 mfrc522(SS_PIN, RST_PIN);
// mfrc522 nesnesinin adresini (&) geciyoruz
NfcAdapter nfc = NfcAdapter(&mfrc522);

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();
  Serial.println("\n--- NFC GITHUB YAZICI BASLATILDI ---");
  Serial.println("Mavi anahtarligi okuyucuya yaklastirin...");
}

void loop() {
  // Yakinda bir tag var mi kontrol et
  if (nfc.tagPresent()) {
    Serial.println("Kart algilandi! Yazma islemi basliyor...");
    
    NdefMessage message = NdefMessage();
    // Telefonun dogrudan acacagi linki buraya ekliyoruz
    message.addUriRecord("https://github.com/Turan16-k"); 

    bool success = nfc.write(message);
    
    if (success) {
      Serial.println("---------------------------------------");
      Serial.println("YAZMA BASARILI!");
      Serial.println("Artik telefonunuzla test edebilirsiniz.");
      Serial.println("---------------------------------------");
    } else {
      Serial.println("HATA: Yazma islemi basarisiz oldu.");
      Serial.println("Kart kilitli olabilir veya formatlanmasi gerekebilir.");
    }
    
    // Sürekli yazmayi önlemek için bekleme
    delay(5000); 
    Serial.println("\nYeni bir kart bekliyor...");
  }
}