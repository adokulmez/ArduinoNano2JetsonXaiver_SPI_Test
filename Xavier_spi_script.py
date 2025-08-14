import spidev
import time

spi = spidev.SpiDev()
spi.open(0, 0)  # SPI bus 0, device 0
spi.max_speed_hz = 1000000  # 1 MHz

while True:
    resp = spi.xfer2([1])  # 1 gönder (LED yak), Arduino'dan veri al
    print("Alınan veri:", resp[0])
    time.sleep(1)  # Her saniye sorgula (düzenli iletişim)