# Clash of Clans: Army Training Simulator (C++)

Proyek ini adalah aplikasi simulasi pelatihan dan manajemen pasukan (*Army Training Simulator*) berbasis *console* menggunakan bahasa C++. Seluruh struktur data dibangun secara manual menggunakan *pointer* dan alokasi memori dinamis tanpa *library container* bawaan (seperti `<queue>` atau `<vector>`), serta hanya menggunakan `#include <iostream>`.

## Gambaran Umum & Aturan Simulasi
* **Struktur Data Utama:**
  * **Queue (*Single Linked List* dengan `head` dan `tail`)** untuk memodelkan antrean pelatihan pasukan di *Barracks* menggunakan prinsip FIFO (*First-In, First-Out*).
  * **Binary Search Tree (BST)** untuk menyimpan katalog sekaligus data seluruh jenis pasukan di *Army Camp* berdasarkan kunci unik `id`.
* **Kapasitas Maksimal Army Camp:** `150` *housing space* (`MAX_CAMP_CAPACITY`). Slot kapasitas yang tersedia dihitung secara dinamis dari sisa ruang yang belum terpakai di *Army Camp* maupun di antrean *Barracks*.
* **Level & Upgrade:** Setiap jenis pasukan mulai dari Lv. 1 dan dapat di-*upgrade* hingga maksimal Lv. 5 (`MAX_LEVEL`). Setiap kenaikan level menambah *damage* sebesar **20%** (`currentDamage * 1.2`) dan sifatnya permanen hingga program ditutup.
* **Katalog Pasukan Default (6 Jenis):**
  | ID | Nama Pasukan | Base Damage | Housing Space |
  | :-: | :--- | :-: | :-: |
  | 1 | Barbarian | 9.0 | 1 |
  | 2 | Archer | 8.0 | 1 |
  | 3 | Giant | 12.0 | 5 |
  | 4 | Dragon | 140.0 | 20 |
  | 5 | P.E.K.K.A | 260.0 | 25 |
  | 6 | Electro Dragon | 910.0 | 30 |

---

## Struktur File Proyek
1. **`CoC.h`** — File *header* yang berisi konstanta global, definisi tipe data (`struct` & `typedef` pointer), dan deklarasi (prototipe) seluruh fungsi.
2. **`CoC.cpp`** — File implementasi yang berisi logika lengkap dari seluruh operasi primitif *Queue*, operasi *BST*, serta mekanik utama simulasi.
3. **`main.cpp`** — File utama yang menjalankan antarmuka menu interaktif, membaca input pengguna, dan menghubungkan seluruh fungsi dari `CoC.cpp`.
4. **`ArmyTrainingSimulator.cbp`** — File konfigurasi proyek agar seluruh kode dapat langsung dibuka dan dijalankan di **Code::Blocks**.

---

## Penjelasan Kode per File

### 1. `CoC.h` (Deklarasi Struktur Data & Konstanta)

#### Konstanta Global
* `MAX_LEVEL = 5`: Batas level tertinggi untuk *upgrade* pasukan.
* `MAX_CAMP_CAPACITY = 150`: Batas total *housing space* gabungan antara *Army Camp* dan antrean *Barracks*.

#### Struktur Data Queue (*Barracks*)
* `typedef struct QueueNode *address;`: Alias tipe pointer yang menunjuk ke simpul antrean.
* **`struct QueueNode`**: Menyimpan satu pesanan pelatihan di dalam antrean:
  * `troopId`: ID jenis pasukan yang dipesan.
  * `troopName`: Nama pasukan.
  * `quantity`: Jumlah unit yang dipesan dalam satu antrean.
  * `totalSpace`: Total bobot ruang pesanan (`housingSpace * quantity`).
  * `next`: Pointer menuju simpul antrean berikutnya.
* **`struct BarracksQueue`**: Menyimpan informasi utama antrean:
  * `head`: Pointer ke elemen paling depan (yang akan keluar lebih dulu saat `dequeue`).
  * `tail`: Pointer ke elemen paling belakang (tempat elemen baru masuk saat `enqueue`).
  * `count`: Jumlah pesanan (simpul) di dalam antrean.
  * `queuedSpace`: Total bobot ruang dari seluruh pasukan yang sedang mengantre.

#### Struktur Data Binary Search Tree (*Katalog & Army Camp*)
* `typedef struct TroopNode *adrTroop;`: Alias tipe pointer yang menunjuk ke simpul pohon.
* **`struct TroopNode`**: Menyimpan data satu jenis pasukan secara terpusat:
  * `id`: Kunci unik (*key*) untuk penyusunan dan pencarian di BST.
  * `name`: Nama pasukan.
  * `level`: Level pasukan saat ini (bersifat persisten selama program berjalan).
  * `currentDamage`: Nilai *damage* per unit sesuai level saat ini.
  * `housingSpace`: Bobot ruang per 1 unit pasukan.
  * `quantityInCamp`: Jumlah unit pasukan jenis ini yang sudah siap tempur di *Army Camp*.
  * `left` & `right`: Pointer ke cabang anak kiri dan anak kanan pada BST.

---

### 2. `CoC.cpp` (Implementasi Logika Program)

#### A. Operasi Primitif Queue (*Barracks*)
* **`initQueue(Q)`**: Menyiapkan antrean kosong dengan mengatur `head = nullptr`, `tail = nullptr`, `count = 0`, dan `queuedSpace = 0`.
* **`isQueueEmpty(Q)`**: Mengecek apakah antrean kosong (`Q.head == nullptr`).
* **`allocateQueueNode(...)`**: Membuat simpul `QueueNode` baru di memori dinamis (`new QueueNode`) dan mengisi data pesanan pasukan.
* **`enqueue(Q, P)`**: Memasukkan simpul `P` ke bagian belakang antrean (`tail`). Jika antrean kosong, `head` dan `tail` sama-sama menunjuk ke `P`. Setelah itu, `count` dan `queuedSpace` diperbarui.
* **`dequeue(Q, P)`**: Mengeluarkan simpul terdepan (`head`) dan menyimpannya ke variabel `P`. Pointer `head` digeser ke `head->next` (jika menjadi kosong, `tail` ikut di-set `nullptr`), lalu `count` dan `queuedSpace` dikurangi.
* **`showQueue(Q)`**: Menampilkan seluruh daftar pesanan di *Barracks* secara berurutan dari `head` hingga `tail`, lengkap dengan penanda `<-- (Head)` pada antrean terdepan.

#### B. Operasi Primitif & Traversal BST (*Army Camp*)
* **`allocateTroopNode(...)`**: Membuat simpul `TroopNode` baru dengan level awal `1`, `quantityInCamp = 0`, serta `left = right = nullptr`.
* **`insertTroopTree(root, P)`**: Menyisipkan simpul pasukan `P` ke dalam BST secara rekursif berdasarkan nilai `id` (ID lebih kecil masuk cabang kiri, ID lebih besar masuk cabang kanan).
* **`searchTroopTree(root, id)`**: Mencari alamat simpul pasukan berdasarkan `id` secara rekursif. Jika `id` cocok, alamat simpul dikembalikan; jika tidak, pencarian langsung diarahkan ke cabang kiri atau kanan yang sesuai.
* **`initDefaultTroops(root)`**: Mengisi BST di awal program dengan 6 jenis pasukan default (ID 1 sampai 6).
* **`showTroopCatalog(root)`**: Melakukan penelusuran *In-Order* (*kiri -> tengah -> kanan*) untuk menampilkan seluruh daftar jenis pasukan secara terurut dari ID 1 hingga 6.
* **`showArmyCampSummary(root, hasTroops)`**: Melakukan penelusuran *In-Order* untuk menampilkan rangkuman pasukan yang ada di *Army Camp* (hanya mencetak jenis pasukan dengan `quantityInCamp > 0`), mencakup nama, jumlah unit, level, *damage*/unit, dan total *damage*.
* **`calculateAllArmyDamage(root)`**: Melakukan penelusuran *Post-Order* (*kiri -> kanan -> tengah*) secara rekursif untuk menjumlahkan seluruh `currentDamage * quantityInCamp` dari setiap simpul di BST.
* **`resetArmyQuantities(root)`**: Menelusuri seluruh simpul BST untuk mereset `quantityInCamp` menjadi `0` setelah serangan selesai, tanpa menghapus simpul agar data `level` dan `currentDamage` hasil *upgrade* tetap tersimpan.
* **`destroyTree(root)`**: Melakukan penghapusan memori seluruh simpul BST secara *Post-Order* (`delete root`) saat program ditutup agar tidak terjadi kebocoran memori (*memory leak*).

#### C. Mekanik Utama Simulasi
* **`getRemainingSpace(usedCampSpace, Q)`**: Menghitung sisa slot kapasitas yang tersedia dengan rumus `MAX_CAMP_CAPACITY - usedCampSpace - Q.queuedSpace`.
* **`trainTroop(Q, armyRoot, troopId, qty, usedCampSpace)`**:
  1. Memeriksa apakah sisa slot kapasitas masih lebih dari 0 dan jumlah pesanan (`qty`) valid (> 0).
  2. Mencari data pasukan di BST menggunakan `searchTroopTree(armyRoot, troopId)`.
  3. Menghitung bobot yang dibutuhkan (`housingSpace * qty`) dan menolaknya jika melebihi sisa slot kapasitas.
  4. Jika muat, simpul antrean baru dibuat dan dimasukkan ke *Barracks* melalui `enqueue`.
* **`finishAllTraining(Q, armyRoot, usedCampSpace)`**:
  1. Mengeluarkan seluruh isi antrean satu per satu menggunakan perulangan `dequeue` hingga antrean kosong (`NIL`).
  2. Untuk setiap pesanan yang keluar, fungsi mencari simpul pasukan terkait di BST, menambahkan jumlahnya ke `quantityInCamp`, menambahkan bobotnya ke `usedCampSpace`, lalu menghapus simpul antrean dari memori (`delete P`).
* **`upgradeTroop(armyRoot, id)`**: Mencari pasukan berdasarkan `id` di BST. Jika ditemukan dan levelnya belum mencapai `5`, level dinaikkan 1 tingkat dan `currentDamage` dikalikan `1.2`.
* **`attackAll(armyRoot, usedCampSpace, totalDamage)`**: Memastikan *Army Camp* tidak kosong, menghitung total kekuatan serangan lewat `calculateAllArmyDamage`, menambahkannya ke akumulasi `totalDamage`, lalu mereset seluruh jumlah pasukan di camp (`resetArmyQuantities`) dan mengembalikan `usedCampSpace` menjadi `0`.

---

### 3. `main.cpp` (Alur Menu Interaktif)

Saat program dijalankan, `main()` melakukan inisialisasi:
* Membuat `BarracksQueue` kosong (`initQueue`).
* Membuat BST berisi 6 jenis pasukan default (`initDefaultTroops`).
* Mengatur `usedCampSpace = 0` dan `totalDamage = 0.0`.

Program kemudian berjalan di dalam perulangan `do-while` yang selalu menampilkan status terkini (*Army Camp*, *Antrean*, *Sisa Slot*, dan *Total Damage*) beserta 7 pilihan menu:
* **Menu 1 — Latih Pasukan:** Menampilkan katalog pasukan dari BST, meminta input `ID Troops` dan `Jumlah Pasukan`, lalu memanggil `trainTroop`.
* **Menu 2 — Lihat Antrean Barracks:** Memanggil `showQueue` untuk menampilkan daftar pesanan yang sedang mengantre.
* **Menu 3 — Selesaikan Semua Antrean:** Memanggil `finishAllTraining` untuk memindahkan seluruh antrean dari *Barracks* ke *Army Camp*.
* **Menu 4 — Lihat Rangkuman Army Camp:** Memanggil `showArmyCampSummary` untuk menampilkan rangkuman pasukan yang siap tempur.
* **Menu 5 — Upgrade Level Pasukan:** Menampilkan katalog, meminta input `ID Troops`, lalu memanggil `upgradeTroop`.
* **Menu 6 — Serang dengan Semua Pasukan:** Memanggil `attackAll` untuk mengerahkan seluruh pasukan dan menghitung *damage* serangan.
* **Menu 0 — Keluar:** Membersihkan seluruh memori BST (`destroyTree`) serta sisa node di antrean (`dequeue` + `delete`), lalu menghentikan program.

---

## Cara Menjalankan Program

### Menggunakan Code::Blocks
1. Buka file **`ArmyTrainingSimulator.cbp`** di Code::Blocks.
2. Tekan tombol **F9** (atau klik menu **Build -> Build and run**).

### Menggunakan Terminal (g++)
```powershell
g++ -std=c++11 main.cpp CoC.cpp -o main.exe
.\main.exe
```
