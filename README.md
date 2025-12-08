# SMART INVENTORY & WAREHOUSE ENVIRONMENT MONITORING

## Introduction to the problem and the solution

Dalam era industri modern, supply chain bergerak semakin cepat sehingga efisiensi pengelolaan gudang menjadi faktor krusial bagi keberlangsungan bisnis, namun banyak sistem pergudangan masih mengandalkan proses manual yang rentan terhadap human error dan keterlambatan pembaruan informasi stok. Selain itu, pengabaian terhadap kondisi lingkungan penyimpanan seperti suhu dan kelembapan sering menyebabkan kerusakan barang, terutama untuk produk sensitif. 

Untuk menjawab tantangan ini, proyek Smart Inventory & Warehouse Environment Monitoring diusulkan sebagai solusi yang mengintegrasikan otomasi pendataan stok berbasis QR/Barcode dengan pemantauan lingkungan secara real-time melalui jaringan Mesh yang menghubungkan dua node utama: Sensor Node berbasis ESP32 dengan sensor DHT11 untuk mengukur suhu dan kelembapan, serta Root Node berbasis ESP32-CAM yang berfungsi sebagai pemindai dan gateway transaksi. Seluruh data lingkungan dan transaksi dikirimkan ke dashboard Node-RED yang menampilkan daftar barang dan kondisi ruangan, lengkap dengan tombol untuk melakukan scan, konfirmasi transaksi, dan pembatalan. Ketika transaksi dikonfirmasi, sistem secara otomatis mengirimkan permintaan REST API ke basis data untuk memperbarui stok, sehingga solusi ini mampu meminimalisir kesalahan pencatatan, meningkatkan akurasi manajemen inventaris, serta menjaga kualitas barang melalui monitoring lingkungan yang terpadu dan real-time.

## Hardware design and implementation details
ESP32 berfungsi sebagai komponen utama dari node monitoring. ESP32 memiliki fitur Wi-Fi yang mendukung mode Access Point serta Mesh yang memungkinkan komunikasi low-power antar perangkat ESP. Pada node ini, ESP32 bertugas membaca data dari sensor DHT11 dan mengirimkan data tersebut ke Root Node.

DHT11 adalah sensor suhu dan kelembapan yang digunakan untuk mendapatkan suhu serta kelembapan lingkungan di area sekitar sensor terletak. Komponen inilah yang akan memungkinkan ESP32 untuk menjalankan fungsionalitas node monitoring-nya. Komponen ini akan terpasang kepada salah satu pin GPIO dari ESP32, dan akan mengirimkan data secara periodik.

ESP32-CAM akan bertindak sebagai Root Node serta scanner. Sebagai Root Node, komponen akan menggabungkan/aggregate data yang dikirimkan oleh semua Sensor Node. Sebagai scanner, komponen akan memindai QR code yang terletak pada barang dan menyimpan string data yang terbaca. Komponen ini akan mengirim dan menerima semua data tersebut menggunakan protokol MQTT dengan tujuan dashboard Node-RED.

## Network infrastructure

The code uses the WiFi library to connect to a WiFi network and the Arduino MQTT Client library to communicate with the ThingsBoard server over MQTT. The ESP32 connects to the WiFi network and the ThingsBoard server using the following credentials: WiFi SSID, WiFi password, ThingsBoard server address, and ThingsBoard access token. The ESP32 uses the PubSubClient library to connect to the ThingsBoard server and the ArduinoHttpClient library to send HTTP requests to the ThingsBoard server. 

## Software implementation details

Berikut adalah beberapa library yang digunakan pada pengembangan proyek ini:
DHT.h = Library untuk mengakuisisi data suhu dan kelembapan dari sensor DHT11
ESP32QRCodeReader.h = Library untuk digunakan pada ESP32-CAM untuk memproses dan mendekode informasi QR Code.
painlessMesh.h: Library yang digunakan pada ESP32 untuk dapat membuat sebuah Mesh Network.
PubSubClient.h: Library untuk menangani protokol komunikasi MQTT antara perangkat dan broker.

Sistem Smart Inventory & Warehouse Environment Monitoring mengintegrasikan 2 domain utama, yaitu pemrograman untuk hardware (ESP32 dan ESP32-CAM), dan pemrograman backend server menggunakan Node JS untuk manajemen data dan logic. Seluruh data yang dikirim dari perangkat akan disimpan di dalam database PostgreSQL yang dihosting pada Platform Neon.

Sistem ini menggunakan painlessMesh untuk komunikasi antar-node dan fitur FreeRTOS (xTaskCreate dan xTimerCreate) untuk manajemen waktu. Implementasi software dibagi berdasarkan fungsi node, Leaf Node dan Root Node. Pada Leaf Node, algoritma program bertujuan untuk untuk mengumpulkan data lingkungan menggunakan library DHT.h. Program akan melakukan pembacaan suhu dan kelembapan secara siklik dengan interval waktu yang telah ditetapkan. 

Algoritma dimulai dengan inisiasi objek sensor pada pin GPIO yang ditentukan. Dalam siklus utamanya, program membaca data kelembapan dan suhu secara periodik setiap 2 detik. Sistem dilengkapi dengan mekanisme penanganan kesalahan (error handling) sederhana; jika sensor gagal memberikan nilai numerik yang valid (isnan), sistem akan memberikan notifikasi kegagalan dan mencoba ulang pada siklus berikutnya, memastikan integritas data sebelum dikirimkan.

Root Node berfungsi sebagai pusat pengumpulan data dari node lain dan mengirimkannya ke Neon. Node ini menggunakan MQTTSendTimer untuk memicu pengiriman data rata-rata ke broker MQTT setiap 2,5 detik tanpa mengganggu proses penerimaan data mesh. Dari data Leaf Node diterima melalui fungsi callback mesh, di mana string pesan diparsing untuk mendapatkan nilai suhu dan kelembapan. 

Software pada ESP32-CAM dirancang sebagai klien MQTT yang menunggu perintah (trigger) dari topik warehouse.scanner/startScan. Saat perintah diterima, fungsi callback akan mengaktifkan pembacaan QR Code. Jika valid, perangkat melakukan validasi stok ke server melalui HTTP Request dan memberikan umpan balik ke dashboard.

Sistem backend dibuat dengan menggunakan Node.js untuk menangani manajemen data dan logika transaksi. Sistem penyimpanan data menggunakan PostgreSQL yang dihosting pada layanan Neon. Skema basis data terdiri atas tabel items untuk menyimpan status inventaris gudang dan tabel cart untuk menampung data transaksi sementara. Data disimpan menggunakan sistem manajemen basis data PostgreSQL yang di-hosting di Neon. Terdapat fungsi payAllCartItems yang berfungsi untuk menangani transaksi pembayaran. Fungsi ini mengurangi stok barangg pada tabel items berdasarkan jumlah di cart, kemudian menghapus record list item yang ada di cart.

<img width="558" height="871" alt="unnamed" src="https://github.com/user-attachments/assets/00050ba8-8649-4786-9cc4-e01616242b61" />


## Test results and performance evaluation

Pengujian dilakukan dengan menghadapkan ESP32-CAM pada kode QR sampel. Berdasarkan log pada Serial Monitor (Gambar 3.1), perangkat berhasil mendeteksi dan mendekode citra menjadi payload string yang valid (URL API: .../cart/addCart/itm-0004). Selain itu, log menunjukkan bahwa perangkat berhasil melakukan Handshake dengan server backend, ditandai dengan diterimanya HTTP Response Code: 200. Kode ini mengindikasikan bahwa permintaan untuk menambahkan barang ke keranjang telah sukses diterima dan diproses oleh server tanpa kesalahan koneksi.

![WhatsApp Image 2025-12-08 at 14 52 23](https://github.com/user-attachments/assets/3f9571cc-63a2-4861-b33a-c1a46cdb9e8b)

Data yang dikirimkan oleh ESP32-CAM diverifikasi keterbacaannya pada dashboard Node-RED. Seperti terlihat pada Fig 7, widget tabel "Scanned Items" secara otomatis terisi dengan data barang yang sesuai dengan ID yang dipindai (itm-0004, Nama: "WE ARE", Harga: 11.12). Indikator status pada dashboard juga berubah menjadi "Carts retrieved successfully", memberikan umpan balik visual yang jelas kepada pengguna bahwa data telah sinkron antara perangkat keras dan tampilan antarmuka.

![WhatsApp Image 2025-12-08 at 14 59 35](https://github.com/user-attachments/assets/713e4ca9-940e-4325-a416-f225a6a85d00)
![WhatsApp Image 2025-12-08 at 15 00 08](https://github.com/user-attachments/assets/149719a6-37ba-4c7e-a582-0b11da6b76d5)

Pengujian tahap akhir memvalidasi logika pengurangan stok saat transaksi pembayaran dilakukan. Kami membandingkan kondisi data pada tabel items di basis data PostgreSQL sebelum dan sesudah button ‘Pay Items’ ditekan. Pada Fig 9 dapat dilihat bahwa terjadi pengurangan stok setelah button ‘Pay Items’ ditekan. Selain itu, pada dashboard di Fig 8 dapat dilihat bahwa terdapat pesan "Carts deleted successfully" dan tabel kembali kosong, menandakan bahwa sistem backend berhasil menjalankan fungsi payAllCartItems yang membersihkan keranjang belanja setelah stok berhasil diperbarui.

<img width="750" height="183" alt="image" src="https://github.com/user-attachments/assets/f0674fe4-f39e-4a5b-ba2e-6ba7e813998f" />

![WhatsApp Image 2025-12-08 at 23 25 27](https://github.com/user-attachments/assets/2195635f-6fde-4c24-ad1a-8d1bda6be36e)

erdasarkan hasil pengujian di atas, sistem secara umum telah berfungsi sesuai dengan kriteria penerimaan (acceptance criteria). Modul ESP32-CAM mampu memindai kode dengan responsif, dan integrasi ke Node-RED berjalan secara real-time. Logika backend juga berjalan dengan baik dalam menangani operasi aritmatika stok sehingga mencegah terjadinya inkonsistensi data. Namun, terdapat catatan evaluasi minor pada proses pemindaian. Kualitas pencahayaan sangat mempengaruhi kecepatan fokus kamera ESP32-CAM, yang terkadang menyebabkan kegagalan decoding pada percobaan pertama. Selain itu, ketergantungan pada koneksi Wi-Fi berarti sistem memerlukan jaringan yang stabil untuk menjamin pengiriman HTTP Request berhasil.

## Conclusion and future work

Proyek Smart Inventory & Warehouse Environment Monitoring System telah berhasil diimplementasikan sebagai solusi terpadu untuk mengatasi inefisiensi pencatatan stok manual dan kurangnya pengawasan kondisi lingkungan gudang, dengan memanfaatkan Mesh Network untuk pemantauan suhu dan kelembapan serta ESP32-CAM sebagai pemindai mandiri bagi proses transaksi. Hasil pengujian menunjukkan bahwa integrasi antara perangkat keras, backend server, dan dashboard Node-RED bekerja stabil dan responsif, mampu menyajikan data lingkungan secara real-time, serta memastikan validasi dan pembaruan stok melalui pemindaian QR yang tersinkronisasi dengan basis data PostgreSQL secara akurat, sehingga mengurangi human error dan menjaga integritas data stok.
