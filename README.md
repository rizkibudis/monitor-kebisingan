# monitor-kebisingan

<p align="center">
  <img src="banner.svg" alt="Animasi batang level suara" width="600">
</p>

<p align="center"><b>Ssst... ruangan ini punya telinga! 🤫</b></p>

---

## 🎧 Apa Ini?

**Monitor Kebisingan** adalah "penjaga perpustakaan" versi elektronik. Ia memantau suara di sekitar dan memberi tanda lewat lampu saat suasana mulai terlalu ramai.

## 🚦 Tingkat Keramaian

| Lampu | Status | Artinya |
|:---:|---|---|
| 🟢 | Tenang | Cocok untuk belajar |
| 🟡 | Mulai ramai | Kecilkan suara, ya |
| 🔴 | Berisik | Waktunya "ssst!" |

## ⚡ Cara Kerja

```mermaid
flowchart LR
    A[🗣️ Suara] --> B[🎙️ Sensor suara] --> C[🧠 Arduino] --> D[🚦 LED indikator]
```

## 🧰 Perlengkapan

- Arduino Uno sebagai otak
- Modul sensor suara KY-037 sebagai telinga
- LED hijau, kuning, dan merah beserta 3 resistor 220 Ω
- Breadboard dan kabel jumper

## 📍 Cocok Dipasang Di

📚 Perpustakaan · 🏫 Ruang kelas · 🏥 Klinik · 🛏️ Kamar bayi

## 📝 Catatan

Sensor KY-037 menunjukkan naik turunnya suara, **bukan nilai desibel terkalibrasi**. Untuk pengukuran resmi, gunakan sound level meter.

## 💡 Ide Pengembangan

- [ ] Tampilkan level suara di layar OLED
- [ ] Simpan riwayat kebisingan
- [ ] Kirim notifikasi ke ponsel dengan ESP32
