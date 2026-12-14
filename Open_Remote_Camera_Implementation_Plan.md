# Open Remote Camera

## Implementation Plan

**Status:** Draft untuk ditinjau sebelum coding\
**Nama proyek:** Open Remote Camera\
**Jenis aplikasi:** Desktop open-source untuk remote shooting kamera
digital\
**Kamera referensi awal:** Canon EOS 60D\
**Target sistem operasi:** - macOS Ventura 13 atau lebih baru - Windows
10 atau lebih baru - Ubuntu 24.04 LTS atau lebih baru

------------------------------------------------------------------------

## 1. Ringkasan proyek

Open Remote Camera adalah aplikasi desktop lintas platform yang berfokus
pada pengendalian kamera dari komputer melalui koneksi USB. Aplikasi ini
dirancang sebagai alat remote shooting yang ringan dan praktis, bukan
sebagai aplikasi pengelolaan atau pengolahan foto.

Prioritas utama antarmuka adalah **Live View berukuran besar**. Pengguna
harus dapat memantau gambar dari kamera dengan nyaman pada layar laptop
maupun monitor eksternal berukuran besar. Kontrol kamera ditempatkan
sebagai elemen pendukung dan tidak boleh mengambil alih ruang preview.

Versi pertama dikembangkan dan diuji menggunakan Canon EOS 60D. Dukungan
kamera Canon lain atau merek lain dapat dipertimbangkan setelah fondasi
dan perilaku kamera referensi stabil.

### Tujuan utama

1.  Menyediakan Live View yang jelas, besar, dan responsif.
2.  Memungkinkan pengguna mengambil foto dari komputer.
3.  Menampilkan dan mengendalikan parameter kamera yang benar-benar
    didukung perangkat.
4.  Mengunduh hasil pemotretan ke komputer.
5.  Menyediakan pengalaman yang konsisten pada macOS, Windows, dan
    Linux.
6.  Menjaga aplikasi tetap fokus, ringan, dan mudah dipelihara.

### Bukan tujuan proyek

Versi awal tidak ditujukan untuk menjadi pengganti Capture One,
Lightroom, atau aplikasi digital asset management. Karena itu, fitur
berikut berada di luar ruang lingkup:

-   Pengolahan dan pengembangan RAW.
-   Katalog foto dan manajemen perpustakaan gambar.
-   Retouching atau penyuntingan foto.
-   Sinkronisasi cloud.
-   Sistem preset dan workflow studio yang kompleks.
-   Dukungan semua merek dan model kamera sejak rilis pertama.

------------------------------------------------------------------------

## 2. Prinsip desain dan pengalaman pengguna

### 2.1 Live View-first

Live View merupakan area paling penting dalam aplikasi.

Ketentuan desain:

-   Area preview menjadi elemen terbesar pada jendela utama.
-   Target awal adalah sekitar 70--80% ruang kerja efektif untuk preview
    pada tata letak desktop lebar. Angka ini merupakan sasaran desain,
    bukan batas kaku.
-   Rasio aspek gambar kamera dipertahankan; gambar tidak boleh
    diregangkan.
-   Preview menggunakan mode *fit to window* sebagai tampilan awal.
-   Pengguna dapat menyembunyikan panel kontrol untuk memperluas area
    preview.
-   Mode fullscreen tersedia tanpa memaksa gambar memenuhi layar dengan
    distorsi.
-   Ukuran dan tata letak menyesuaikan resolusi layar serta skala
    tampilan sistem operasi.

### 2.2 Kontrol yang mudah dijangkau

Kontrol pemotretan utama harus mudah ditemukan tanpa menutupi Live View:

-   Tombol shutter/release.
-   Autofocus, jika didukung kamera dan backend.
-   Kontrol manual focus, jika didukung.
-   ISO.
-   Shutter speed.
-   Aperture.
-   White balance.
-   Status koneksi kamera dan aktivitas transfer.

Kontrol yang tidak didukung oleh kamera harus dinonaktifkan atau
ditampilkan sebagai tidak tersedia. Aplikasi tidak boleh berpura-pura
berhasil mengubah pengaturan yang sebenarnya ditolak kamera.

### 2.3 Tampilan dan navigasi

-   Tema gelap menjadi pilihan awal.
-   Jendela utama memiliki area Live View, panel kontrol, dan strip
    thumbnail hasil pemotretan.
-   Panel kontrol dapat ditampilkan atau disembunyikan.
-   Double-click pada area preview dapat digunakan untuk masuk atau
    keluar dari fullscreen, selama tidak mengganggu interaksi lain.
-   Pintasan keyboard disediakan untuk fungsi utama dan dapat
    disesuaikan kemudian.
-   Status koneksi, Live View, pemotretan, dan transfer harus terlihat
    jelas.

------------------------------------------------------------------------

## 3. Platform dan teknologi

### 3.1 Stack yang diusulkan

  -----------------------------------------------------------------------
  Komponen                Pilihan awal            Catatan
  ----------------------- ----------------------- -----------------------
  Bahasa                  C++                     Untuk aplikasi inti dan
                                                  integrasi backend

  UI framework            Qt 6                    Antarmuka desktop
                                                  lintas platform

  Build system            CMake                   Konfigurasi build yang
                                                  konsisten

  Camera backend          libgphoto2              Lapisan komunikasi
                                                  kamera utama yang akan
                                                  divalidasi

  USB/PTP                 Melalui backend kamera  Hindari implementasi
                                                  protokol kamera sendiri
                                                  pada MVP

  Pengujian               Qt Test dan pengujian   Kamera fisik tetap
                          perangkat nyata         menjadi acuan utama

  Version control         Git                     Pengembangan
                                                  menggunakan branch
                                                  terpisah
  -----------------------------------------------------------------------

Versi Qt 6 yang dipilih harus diperiksa kompatibilitasnya dengan macOS
Ventura 13, Windows 10, dan Ubuntu 24.04. Jangan menaikkan versi
dependensi hanya karena tersedia versi terbaru apabila hal itu
menghilangkan dukungan sistem operasi minimum.

### 3.2 Catatan penting tentang backend

libgphoto2 menjadi pilihan awal karena bersifat open-source dan memiliki
dukungan untuk berbagai kamera, termasuk sejumlah model Canon. Namun,
dukungan lintas platform tidak boleh diasumsikan seragam.

Sebelum pengembangan UI utama, lakukan validasi teknis berikut:

-   Apakah libgphoto2 dapat dibangun dan dijalankan secara andal pada
    ketiga target OS?
-   Apakah Canon EOS 60D dapat terdeteksi dan dikendalikan melalui
    koneksi USB?
-   Apakah Live View dapat diambil secara berulang tanpa membuat kamera
    atau aplikasi macet?
-   Apakah pengaturan kamera dapat dibaca dan diubah?
-   Apakah hasil foto dapat diunduh?
-   Apakah proses koneksi dan pemutusan kamera dapat dipulihkan dengan
    aman?

**Windows merupakan risiko teknis yang perlu diuji sejak awal.**
Pastikan ketersediaan build, dependensi USB, dan perilaku backend pada
Windows 10 sebelum menetapkan libgphoto2 sebagai satu-satunya backend
untuk semua platform.

Jika backend yang sama tidak layak pada salah satu OS, evaluasi adapter
backend khusus platform. Jangan mencampur kode khusus OS ke dalam UI.

### 3.3 Batasan SDK Canon

Canon EDSDK dapat dievaluasi sebagai alternatif apabila ada kebutuhan
teknis yang tidak dapat dipenuhi backend open-source. Namun, EDSDK
memiliki ketentuan lisensi dan distribusi tersendiri. Penggunaan atau
redistribusinya tidak boleh diasumsikan kompatibel dengan lisensi proyek
Apache 2.0.

Untuk menjaga arah open-source, pilihan pertama tetap backend
open-source. Setiap alternatif proprietary harus dipisahkan secara
arsitektural dan ditinjau ketentuan redistribusinya sebelum digunakan.

------------------------------------------------------------------------

## 4. Ruang lingkup fitur

### 4.1 MVP --- wajib untuk versi pertama

  -----------------------------------------------------------------------
  Fitur                               Persyaratan
  ----------------------------------- -----------------------------------
  Deteksi kamera                      Mendeteksi Canon EOS 60D melalui
                                      USB

  Koneksi kamera                      Menghubungkan dan memutus koneksi
                                      dengan aman

  Status perangkat                    Menampilkan model kamera dan status
                                      koneksi

  Live View                           Menampilkan preview kamera secara
                                      berkelanjutan

  Preview besar                       Memanfaatkan area utama jendela

  Fullscreen                          Menampilkan Live View dalam mode
                                      layar penuh

  Rasio aspek                         Mempertahankan proporsi gambar

  Shutter release                     Mengambil foto dari komputer

  Parameter kamera                    Membaca dan mengubah parameter yang
                                      didukung

  Transfer foto                       Mengunduh foto hasil pemotretan ke
                                      komputer

  Folder tujuan                       Memungkinkan pengguna menentukan
                                      lokasi penyimpanan

  Status proses                       Menampilkan status pemotretan dan
                                      transfer

  Penanganan error                    Memberikan pesan yang jelas saat
                                      kamera atau backend gagal
  -----------------------------------------------------------------------

Parameter yang ditargetkan untuk pengujian awal:

-   ISO.
-   Shutter speed.
-   Aperture.
-   White balance.
-   Mode fokus atau autofocus, sejauh didukung.

Daftar ini bukan jaminan bahwa semua parameter tersedia dalam setiap
mode kamera. Kemampuan aktual harus dibuktikan melalui pengujian Canon
EOS 60D.

### 4.2 Fitur setelah MVP

Fitur berikut baru dikerjakan setelah fungsi inti stabil:

-   Zoom preview: Fit, 50%, 100%, dan tingkat pembesaran lain yang masuk
    akal.
-   Focus magnifier untuk memperbesar area tertentu pada preview.
-   Manual focus step control, jika didukung kamera.
-   Histogram.
-   Interval shooting.
-   Bulb shooting.
-   Pengaturan format dan tujuan penyimpanan yang lebih lengkap.
-   Riwayat sesi pemotretan sederhana.

### 4.3 Fitur yang tidak direncanakan

-   Editor foto atau RAW.
-   Katalog dan database perpustakaan foto.
-   Pengolahan batch.
-   Integrasi cloud.
-   Remote shooting melalui internet.
-   Sistem akun pengguna.
-   Fitur AI yang tidak berhubungan langsung dengan pengendalian kamera.

------------------------------------------------------------------------

## 5. Rancangan antarmuka

### 5.1 Jendela utama

Susunan konseptual:

``` text
+------------------------------------------------------------------+
| Open Remote Camera       Camera: EOS 60D       USB: Connected     |
+------------------------------------------------------------------+
|                                      |                            |
|                                      |  CAMERA SETTINGS           |
|                                      |                            |
|                                      |  ISO                       |
|             LIVE VIEW                |  Shutter Speed             |
|                                      |  Aperture                  |
|             LARGE PREVIEW            |  White Balance             |
|                                      |  Focus                     |
|                                      |                            |
|                                      |                            |
+------------------------------------------------------------------+
| [Focus] [Shutter Release] [Status]   |  Recent Captures            |
+------------------------------------------------------------------+
```

Sketsa ini hanya menggambarkan hierarki dan pembagian area, bukan
spesifikasi visual final.

### 5.2 Perilaku Live View

-   Preview dimulai setelah kamera terhubung dan pengguna mengaktifkan
    Live View.
-   Pengguna dapat menghentikan Live View tanpa memutus koneksi kamera.
-   Fullscreen menyediakan jalan keluar yang jelas melalui tombol atau
    keyboard.
-   Preview tidak boleh mengalami peregangan.
-   Ketika panel kontrol disembunyikan, preview menggunakan ruang yang
    tersedia.
-   Jika kamera berhenti mengirim frame, aplikasi menampilkan status
    yang informatif dan menyediakan pemulihan.
-   Perubahan ukuran jendela tidak boleh memaksa kamera memulai ulang
    tanpa alasan.

### 5.3 Focus magnifier

Focus magnifier direncanakan sebagai fitur lanjutan. Pengguna memilih
area pada Live View lalu aplikasi memperbesar area tersebut untuk
membantu pemeriksaan fokus.

Implementasi harus membedakan antara: - Pembesaran tampilan preview di
komputer. - Fitur magnifikasi Live View yang benar-benar disediakan
kamera.

Keduanya tidak boleh dianggap sama. Jika kamera tidak menyediakan
magnifikasi internal, aplikasi dapat memperbesar frame preview yang
diterima, dengan keterbatasan kualitas sesuai resolusi frame tersebut.

------------------------------------------------------------------------

## 6. Arsitektur aplikasi

UI tidak boleh berkomunikasi langsung dengan API libgphoto2. Semua
operasi kamera melewati lapisan layanan agar UI tetap responsif dan
backend dapat diganti atau diperluas.

### 6.1 Komponen utama

1.  **UI Layer**
    -   Jendela utama.
    -   Live View widget.
    -   Panel pengaturan.
    -   Kontrol pemotretan.
    -   Status dan thumbnail.
2.  **Application Layer**
    -   Mengatur alur koneksi kamera.
    -   Mengatur sesi Live View.
    -   Mengatur pemotretan dan transfer.
    -   Memvalidasi permintaan dari UI.
3.  **Camera Service**
    -   Antarmuka umum untuk operasi kamera.
    -   Mengelola status dan siklus hidup perangkat.
    -   Menyediakan kemampuan kamera yang tersedia.
4.  **Camera Backend**
    -   Implementasi awal berbasis libgphoto2.
    -   Adapter khusus platform hanya jika dibutuhkan dan disetujui.
5.  **Storage Service**
    -   Menyimpan file hasil transfer.
    -   Memastikan nama file tidak menimpa file yang sudah ada.
    -   Melaporkan kegagalan penulisan.
6.  **Settings Service**
    -   Menyimpan preferensi aplikasi.
    -   Menyimpan folder tujuan dan preferensi tampilan.
    -   Tidak menyimpan informasi sensitif yang tidak diperlukan.

### 6.2 Diagram alur

``` text
+-----------------------+
|       Qt UI           |
| Live View / Controls  |
+-----------+-----------+
            |
            v
+-----------------------+
|  Application Layer    |
| Session / Commands    |
+-----------+-----------+
            |
            v
+-----------------------+
|     Camera Service    |
| Common Camera API     |
+-----------+-----------+
            |
            v
+-----------------------+
|   Backend Adapter     |
|     libgphoto2        |
+-----------+-----------+
            |
            v
+-----------------------+
| Canon EOS 60D via USB |
+-----------------------+

Capture / Download
        |
        v
+-----------------------+
|    Storage Service    |
+-----------------------+
```

### 6.3 Responsivitas dan thread

Operasi USB, Live View, dan transfer file tidak boleh dijalankan secara
blocking pada UI thread.

Ketentuan:

-   Operasi kamera berjalan pada worker atau mekanisme asynchronous yang
    sesuai.
-   UI menerima pembaruan status dan frame melalui mekanisme komunikasi
    thread-safe.
-   Akses ke satu sesi kamera harus diserialisasi jika backend tidak
    aman untuk akses bersamaan.
-   Penghentian aplikasi harus menghentikan operasi kamera secara
    tertib.
-   Buffer frame harus dibatasi agar penggunaan RAM tidak terus
    bertambah.
-   Error dari backend diterjemahkan menjadi pesan yang dapat dimengerti
    pengguna.

------------------------------------------------------------------------

## 7. Struktur direktori awal

``` text
open-remote-camera/
├── CMakeLists.txt
├── README.md
├── LICENSE
├── CONTRIBUTING.md
├── THIRD_PARTY_NOTICES.md
├── docs/
│   ├── IMPLEMENTATION_PLAN.md
│   ├── ARCHITECTURE.md
│   ├── CAMERA_COMPATIBILITY.md
│   └── TEST_PLAN.md
├── resources/
│   ├── icons/
│   └── themes/
├── src/
│   ├── app/
│   ├── ui/
│   ├── application/
│   ├── camera/
│   │   ├── interfaces/
│   │   └── backends/
│   │       └── gphoto2/
│   ├── storage/
│   └── settings/
├── tests/
│   ├── unit/
│   └── integration/
└── packaging/
    ├── macos/
    ├── windows/
    └── linux/
```

Struktur ini merupakan titik awal. Direktori dapat disesuaikan
berdasarkan hasil validasi teknis, tetapi pemisahan UI, application
layer, backend kamera, dan penyimpanan harus dipertahankan.

------------------------------------------------------------------------

## 8. Tahapan implementasi

### Fase 0 --- Validasi hardware dan backend

**Tujuan:** Membuktikan bahwa Canon EOS 60D dapat digunakan sebelum
membangun aplikasi secara penuh.

Pekerjaan:

-   Menyiapkan Canon EOS 60D dan kabel USB yang sesuai.
-   Memastikan kamera dapat dideteksi pada setiap OS target.
-   Menguji kemampuan libgphoto2 pada masing-masing OS.
-   Menguji pengambilan frame Live View secara berulang.
-   Menguji shutter release.
-   Membaca dan mengubah parameter kamera.
-   Mengunduh file foto.
-   Menguji pemutusan kabel dan koneksi ulang.
-   Mencatat fitur yang tidak didukung atau tidak stabil.

**Gerbang kelulusan:** Ada bukti pengujian nyata untuk koneksi, Live
View, capture, dan transfer pada platform yang ditargetkan. Risiko
Windows harus diselesaikan atau memiliki keputusan backend alternatif
sebelum fase berikutnya.

### Fase 1 --- Fondasi aplikasi

-   Membuat proyek C++ dan Qt 6 dengan CMake.
-   Membuat antarmuka Camera Service.
-   Membuat adapter backend awal.
-   Membuat pengelolaan sesi dan status koneksi.
-   Membuat logging yang dapat membantu diagnosis.
-   Menambahkan pengujian unit untuk logika yang tidak membutuhkan
    kamera fisik.

**Gerbang kelulusan:** Aplikasi dapat dibangun dan dijalankan pada
target pengembangan, serta dapat mendeteksi dan mengelola sesi kamera
dengan aman.

### Fase 2 --- Live View dan kontrol inti

-   Menampilkan frame Live View.
-   Mengatur alur start/stop Live View.
-   Membuat preview responsif terhadap perubahan ukuran jendela.
-   Menambahkan fullscreen.
-   Mempertahankan rasio aspek.
-   Menambahkan shutter release.
-   Menampilkan parameter kamera yang tersedia.
-   Menangani error dan koneksi ulang.

**Gerbang kelulusan:** Live View berjalan stabil, dapat diperbesar
melalui tata letak aplikasi, dan tidak membuat UI macet.

### Fase 3 --- Transfer dan penyimpanan

-   Mengunduh hasil foto setelah capture.
-   Menentukan folder tujuan.
-   Menangani konflik nama file.
-   Menampilkan progres transfer.
-   Menampilkan thumbnail hasil pemotretan.
-   Menangani ruang penyimpanan tidak cukup dan kegagalan penulisan.

**Gerbang kelulusan:** Hasil pemotretan dapat disimpan dan diverifikasi
tanpa kehilangan atau penimpaan file yang tidak disengaja.

### Fase 4 --- Penyempurnaan UI

-   Menyelesaikan tata letak Live View-first.
-   Menambahkan panel kontrol yang dapat disembunyikan.
-   Menambahkan zoom preview.
-   Menambahkan focus magnifier jika layak.
-   Menyediakan tema gelap.
-   Menambahkan pintasan keyboard.
-   Memastikan skala UI nyaman pada laptop dan monitor besar.

**Gerbang kelulusan:** Alur pemotretan dapat digunakan tanpa navigasi
yang membingungkan dan preview tetap menjadi fokus utama.

### Fase 5 --- Build dan distribusi lintas platform

-   Build dan pengujian macOS Ventura.
-   Build dan pengujian Windows 10.
-   Build dan pengujian Ubuntu 24.04 LTS.
-   Menyusun paket distribusi yang sesuai untuk setiap OS.
-   Memeriksa dependensi runtime dan lisensinya.
-   Mendokumentasikan instalasi, izin USB, dan troubleshooting.
-   Menyusun rilis awal setelah seluruh gerbang pengujian terpenuhi.

**Gerbang kelulusan:** Paket dapat dipasang dan dijalankan pada sistem
operasi minimum yang didukung, dengan kamera referensi yang telah diuji.

------------------------------------------------------------------------

## 9. Strategi pengujian

### 9.1 Pengujian perangkat

Canon EOS 60D menjadi perangkat referensi untuk seluruh pengujian
integrasi awal.

Skenario wajib:

-   Kamera terhubung sebelum aplikasi dibuka.
-   Kamera dihubungkan setelah aplikasi dibuka.
-   Kamera dilepas saat Live View aktif.
-   Kabel USB terputus saat transfer.
-   Kamera dimatikan saat aplikasi berjalan.
-   Live View dihentikan dan dimulai kembali.
-   Shutter ditekan berulang.
-   Folder tujuan tidak dapat ditulis.
-   Penyimpanan komputer hampir penuh.
-   Aplikasi ditutup ketika kamera masih terhubung.

### 9.2 Pengujian Live View

Periksa:

-   Frame dapat diterima secara berkelanjutan.
-   Tidak ada pertumbuhan penggunaan RAM yang tidak terkendali.
-   UI tetap responsif.
-   Rasio aspek benar.
-   Fullscreen dan windowed mode berjalan baik.
-   Preview dapat pulih setelah Live View dihentikan atau koneksi
    terganggu.
-   Beban CPU dan penggunaan memori dicatat pada setiap OS.

Jangan menetapkan target FPS atau latensi yang tidak realistis sebelum
mengetahui batas frame Live View yang disediakan EOS 60D dan backend.

### 9.3 Matriks platform

  Platform   Versi minimum      Status pengujian
  ---------- ------------------ ------------------
  macOS      Ventura 13         Belum diuji
  Windows    Windows 10         Belum diuji
  Linux      Ubuntu 24.04 LTS   Belum diuji

Pengujian build tanpa kamera tidak menggantikan pengujian integrasi
dengan EOS 60D.

------------------------------------------------------------------------

## 10. Keamanan, privasi, dan keandalan

-   Koneksi kamera dilakukan secara lokal melalui USB.
-   MVP tidak membutuhkan akun atau layanan cloud.
-   Tidak ada pengiriman foto ke server eksternal.
-   Aplikasi tidak boleh menghapus file pada kartu kamera secara
    otomatis.
-   File hasil transfer tidak boleh menimpa file yang sudah ada tanpa
    persetujuan atau kebijakan yang jelas.
-   Pesan error tidak boleh membocorkan informasi sistem yang tidak
    diperlukan.
-   Log tidak boleh menyimpan isi foto.
-   Semua dependensi pihak ketiga harus dicatat dan diperiksa
    lisensinya.

------------------------------------------------------------------------

## 11. Lisensi dan keterbukaan proyek

**Lisensi yang diusulkan: Apache License 2.0.**

Sebelum lisensi final ditetapkan:

-   Periksa lisensi Qt dan cara distribusinya.
-   Periksa lisensi libgphoto2 serta seluruh dependensi transitif.
-   Catat pemberitahuan lisensi di `THIRD_PARTY_NOTICES.md`.
-   Pastikan aset ikon, font, dan tema memiliki izin penggunaan yang
    sesuai.
-   Jangan menyertakan Canon EDSDK atau komponen proprietary tanpa
    pemeriksaan lisensi dan izin redistribusi.

Nama Canon dan EOS merupakan merek dagang pemiliknya. Open Remote Camera
adalah proyek independen dan tidak boleh menyiratkan dukungan atau
afiliasi resmi dari Canon.

------------------------------------------------------------------------

## 12. Risiko proyek

  -----------------------------------------------------------------------
  Risiko                  Dampak                  Mitigasi
  ----------------------- ----------------------- -----------------------
  Dukungan backend        Tinggi                  Validasi pada Fase 0
  berbeda antar-OS                                

  Live View tidak stabil  Tinggi                  Uji frame loop dan
                                                  pemulihan koneksi

  Parameter kamera        Sedang                  Tampilkan hanya
  terbatas                                        kemampuan yang
                                                  benar-benar tersedia

  UI macet karena operasi Tinggi                  Worker/asynchronous dan
  USB                                             serialisasi akses
                                                  kamera

  Perbedaan paket         Sedang                  Dokumentasi dan build
  dependensi                                      terpisah per OS

  Ketentuan SDK           Tinggi                  Prioritaskan backend
  proprietary                                     open-source dan audit
                                                  lisensi

  Perbedaan perilaku      Sedang                  Gunakan capability
  kamera                                          detection, bukan asumsi
                                                  global
  -----------------------------------------------------------------------

------------------------------------------------------------------------

## 13. Kriteria keberhasilan MVP

MVP dinyatakan layak apabila:

1.  Aplikasi dapat mendeteksi Canon EOS 60D melalui USB.
2.  Pengguna dapat memulai dan menghentikan Live View.
3.  Live View tampil besar, mempertahankan rasio aspek, dan mendukung
    fullscreen.
4.  UI tetap responsif selama Live View berjalan.
5.  Pengguna dapat mengambil foto melalui tombol shutter di aplikasi.
6.  Parameter kamera yang didukung dapat dibaca dan diubah.
7.  Hasil foto dapat ditransfer ke folder komputer.
8.  Kegagalan koneksi atau transfer ditangani dengan pesan yang jelas.
9.  Aplikasi dapat dibangun dan diuji pada ketiga target OS.
10. Dependensi dan lisensi distribusi telah diperiksa.

Dukungan platform tidak boleh diumumkan sebagai stabil hanya berdasarkan
keberhasilan kompilasi. Setiap platform harus melewati pengujian kamera
nyata.

------------------------------------------------------------------------

## 14. Aturan pengembangan

Untuk menjaga proyek tetap terarah:

-   Implementation plan ini menjadi acuan sebelum coding.
-   Perubahan ruang lingkup harus dibahas dan disetujui terlebih dahulu.
-   Jangan menambahkan fitur di luar rencana hanya karena terlihat
    menarik.
-   Jangan mengganti stack utama tanpa alasan teknis yang
    terdokumentasi.
-   Setiap fase harus memiliki hasil yang dapat diuji.
-   Perbaikan error tidak boleh dilakukan dengan mengorbankan fungsi
    yang sudah bekerja.
-   Perubahan backend harus mempertahankan kontrak Camera Service.
-   Setiap rilis harus mencantumkan platform dan kamera yang benar-benar
    telah diuji.
-   Pengujian kamera fisik dilakukan pada perangkat nyata, bukan hanya
    mock atau simulator.

------------------------------------------------------------------------

## 15. Keputusan yang sudah ditetapkan dan yang masih terbuka

### Sudah ditetapkan

-   Nama proyek: Open Remote Camera.
-   Fokus: aplikasi desktop remote shooting.
-   Kamera referensi: Canon EOS 60D.
-   Live View menjadi prioritas utama dan harus menonjol.
-   Target OS: macOS Ventura 13+, Windows 10+, Ubuntu 24.04 LTS+.
-   Bahasa utama: C++.
-   UI framework yang direncanakan: Qt 6.
-   Backend awal yang direncanakan: libgphoto2.
-   Pengolahan RAW dan katalog foto bukan bagian dari MVP.

### Masih perlu divalidasi atau diputuskan

-   Kelayakan libgphoto2 pada Windows 10.
-   Versi Qt 6 yang kompatibel dengan seluruh OS minimum.
-   Daftar parameter EOS 60D yang benar-benar dapat diubah.
-   Perilaku Live View dan autofocus pada setiap OS.
-   Format paket distribusi final.
-   Lisensi final setelah audit seluruh dependensi.
-   Kebutuhan backend alternatif khusus platform.

------------------------------------------------------------------------

## Penutup

Open Remote Camera dibangun dengan satu tujuan yang jelas: memberikan
pengalaman remote shooting yang nyaman tanpa membawa kompleksitas
aplikasi fotografi berukuran besar.

**Prioritas pengembangan adalah koneksi kamera yang andal, Live View
yang dominan, shutter release yang berfungsi, dan transfer foto yang
aman.**

Fitur tambahan hanya boleh masuk setelah kebutuhan inti terbukti stabil
pada Canon EOS 60D dan ketiga platform target.
