<!-- TEKNOFEST-REPOSITORY-NAME:START -->
> **Canonical repository:** `teknofest-roket-ucus-yazilimi`
<!-- TEKNOFEST-REPOSITORY-NAME:END -->

<p align="center">
  <a href="https://www.teknofest.org/">
    <img src="https://img.shields.io/badge/TEKNOFEST_PROJECT-ARAT_DYNAMICS-0B3D91?style=for-the-badge" alt="TEKNOFEST Project by Arat Dynamics" />
  </a>
</p>

# Teknofest Flight Software

![Teknofest Flight Software Banner](assets/banner.png)

![Platform](https://img.shields.io/badge/Platform-STM32%20%7C%20Arduino-blue)
![Language](https://img.shields.io/badge/Language-C%2B%2B%20%2F%20Arduino-org)
![Competition](https://img.shields.io/badge/Context-Teknofest%20Rocket-red)
![License](https://img.shields.io/badge/License-LGPL_3.0-green)

## 📌 Proje Hakkında
Bu proje, **Teknofest Roket Yarışması** için geliştirilen yerli uçuş bilgisayarı yazılımıdır. Sistem, roketin otonom kontrolünü sağlamak, sensör verilerini işlemek ve yer istasyonu ile haberleşmek üzere tasarlanmıştır.

Yazılım, ana uçuş bilgisayarı olarak **STM32F103 (Blue Pill)** ve yedek sistem olarak **Arduino Uno** üzerinde çalışmaktadır. İki kademeli kurtarma sistemini (paraşüt açma) yönetir ve anlık telemetri verisi sağlar.

## 🚀 Özellikler
- **Sensör Füzyonu**: MPU9250 verilerini Madgwick Filtresi ile işleyerek hassas yönelim (oryantasyon) tespiti.
- **PID Kontrol**: Roket stabilizasyonu için aktif fin kontrol algoritması (Quaternion tabanlı).
- **GPS Takibi**: Neo 6M GPS modülü ile konum ve irtifa verisi işleme.
- **Güvenli Çift Kademeli Kurtarma (`RecoverySystem`)**: Non-blocking zamanlı ateşleme, güvenli başlangıç (LOW), arming kilidi, apogee sürüklenme paraşütü ve 600 m ana paraşüt kontrolü.
- **Sayısal Kararlılık & Güvenlik**: 3g kalkış eşiği (`TAKEOFF_ACCELERATION_SQ = 9.0`), `QuaternionPID` ve `asin()` NaN koruması, servo mekanik açı sınırlaması (`45°–135°`).
- **Çift İşlemci**: Yedekli (Redundant) mimari.

## 🛠 Donanım Mimarisi

| Bileşen | Model | Görev |
| :--- | :--- | :--- |
| **Ana İşlemci** | STM32F103C8T6 (Blue Pill) | Sensör okuma, füzyon, PID hesaplama |
| **Yedek İşlemci** | Arduino Uno | Kurtarma sistemi yedeği |
| **IMU** | MPU9250 | 9 Eksen Jiro, İvmeölçer, Manyetometre |
| **GPS** | Neo 6M | Konum ve Hız verisi |
| **Servo Motorlar** | MG995 (x4) | Fin kontrolü |

## 🔌 Bağlantı Şeması (Pinout)

**STM32F103 (Blue Pill) Bağlantıları:**

| Kaynak Pin | Hedef | Açıklama |
| :--- | :--- | :--- |
| **GND** | Ortak GND | Sistem toprak hattı |
| **3.3V** | Sensör VCC | MPU9250 ve GPS Beslemesi |
| **PA7** | MPU9250 MOSI | SPI Veri Hattı |
| **PA6** | MPU9250 MISO | SPI Veri Hattı |
| **PA5** | MPU9250 CLK | SPI Saat Hattı |
| **PA4** | MPU9250 CS | Chip Select |
| **PA2** | Neo 6M RX | UART Haberleşme |
| **PA3** | Neo 6M TX | UART Haberleşme |
| **PB10 / PB11** | Arduino Uno | İki işlemci arası haberleşme |
| **PA6, PA7, PB0, PB1** | MG995 PWM | Servo Motor Sinyalleri |
| **PB12 / PB13** | Piroteknik Sürücü | Sürüklenme (Drogue) & Ana Paraşüt Ateşleme |

## 📥 Kurulum ve Derleme

1. **Repoyu Klonlayın**:
   ```bash
   git clone https://github.com/bahattinyunus/teknofest-roket-ucus-yazilimi.git
   ```
2. **Gerekli Kütüphaneler**: Proje `MadgwickAHRS.h` ve `Neo6MGPS.h` gibi özel başlık dosyalarını içermektedir. Harici bir kütüphane kurulumuna ihtiyacınız olmayabilir, ancak Arduino IDE kullanıyorsanız STM32 eklentisinin (STM32duino) kurulu olduğundan emin olun.
3. **Derleme**:
   - Arduino IDE'yi açın.
   - Kart olarak **"Generic STM32F1 series"** -> **"BluePill F103C8"** seçin.
   - `teknofest-roket-ucus-yazilimi.ino` dosyasını açıp derleyin (Verify).

## 🤝 Katkıda Bulunma
Katkılarınızı bekliyoruz! Lütfen `CONTRIBUTING.md` dosyasını inceleyin.

## 📄 Lisans
Bu proje **LGPL-3.0** lisansı altındadır. Detaylar için `LICENSE` dosyasına bakınız.

<p align="center">
  <img src="https://img.shields.io/badge/TEKNOFEST-2026-0B3D91?style=for-the-badge&logoColor=white" alt="TEKNOFEST 2026" />
  <img src="https://img.shields.io/badge/ARAT_DYNAMICS-ENGINEERING-111827?style=for-the-badge" alt="Arat Dynamics Engineering" />
</p>

<h3 align="center">TEKNOFEST Projesi</h3>

<p align="center">
  <strong>İnovasyon · Mühendislik · Geleceğin Teknolojileri</strong><br/>
  <sub>Designed &amp; engineered by <a href="https://github.com/ARAT-DYNAMICS"><strong>Arat Dynamics</strong></a></sub><br/>
  <sub>Bahattin Yunus ÇETİN</sub>
</p>

<p align="center">
  <a href="https://www.teknofest.org/">TEKNOFEST</a>
  &nbsp;·&nbsp;
  <a href="https://github.com/ARAT-DYNAMICS">Arat Dynamics</a>
</p>
