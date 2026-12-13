# Clash of Clans: Army Training Simulator (C++)

Aplikasi simulasi pelatihan dan manajemen pasukan (*Army Training Simulator*) yang mereplikasi mekanik *Barracks*, *Army Camp*, *Laboratory Upgrade*, dan *Attack* dari game **Clash of Clans** berbasis *console* menggunakan bahasa C++. 

Seluruh struktur data dibangun secara manual menggunakan *pointer* dan alokasi memori dinamis (`new` / `delete`) tanpa menggunakan *library container* STL bawaan (seperti `<queue>`, `<list>`, atau `<vector>`), serta hanya menggunakan `#include <iostream>`.

---

## Daftar Anggota Kelompok
**Kelompok:** Auli Misterius  
**Kelas:** DS-49-01 — Program Studi S1 Sains Data, Telkom University  
**Mata Kuliah:** Struktur Data  

Anggota kelompok :
1. Nurul Aulia Zainal  103052530012  
2. Aufa Fatah Majid  103052500093  
3. Fadzlan Masyian  103052500048  

---

## Fitur Utama Program
1. **Pelatihan Pasukan (*Train Troops* — FIFO Queue):** Memasukkan pesanan pelatihan pasukan ke dalam antrean *Barracks* sesuai prinsip *First-In, First-Out* dengan validasi kapasitas otomatis.
2. **Pemantauan Antrean (*View Barracks Queue*):** Menampilkan seluruh daftar pesanan pelatihan yang sedang mengantre secara berurutan dari `head` hingga `tail`.
3. **Penyelesaian Pelatihan (*Finish All Training*):** Memindahkan seluruh pesanan dari antrean *Barracks* ke *Army Camp* secara berurutan sekaligus membebaskan memori simpul antrean.
4. **Rangkuman Pasukan Siap Tempur (*Army Camp Summary*):** Menampilkan daftar pasukan yang tersedia di *Army Camp* secara terurut berdasarkan ID menggunakan *In-Order Traversal*, lengkap dengan level, *damage* per unit, dan total *damage*.
5. **Peningkatan Level Pasukan (*Upgrade Troop*):** Menaikkan level jenis pasukan dari Lv. 1 hingga maksimal Lv. 5 dengan peningkatan *damage* sebesar **20%** (`currentDamage * 1.2`) per level secara persisten selama sesi program berjalan.
6. **Simulasi Serangan Penuh (*Attack with All Troops*):** Menghitung akumulasi kekuatan tempur seluruh pasukan di *Army Camp* menggunakan *Post-Order Traversal*, mengosongkan jumlah unit di *camp*, namun tetap mempertahankan progres level hasil *upgrade*.
7. **Manajemen Memori Aman (*Memory Leak Prevention*):** Dealokasi seluruh node BST secara *Post-Order* (`destroyTree`) serta pembersihan sisa node pada *Queue* saat keluar dari program.

---

## Gambaran Umum & Aturan Simulasi
* **Kapasitas Maksimal Army Camp:** `150` *housing space* (`MAX_CAMP_CAPACITY`). Sisa ruang dihitung secara dinamis dari kapasitas maksimal dikurangi ruang yang terpakai di *Army Camp* dan ruang yang sedang dipesan di antrean *Barracks* (`150 - usedCampSpace - queuedSpace`).
* **Level & Upgrade:** Setiap jenis pasukan dimulai dari **Lv. 1** dan dapat di-*upgrade* hingga **Lv. 5** (`MAX_LEVEL`). Setiap kenaikan level mengalikan *damage* sebesar `1.2` (+20%) dan bersifat permanen hingga program ditutup.
* **Katalog Pasukan Default (6 Jenis):**

| ID | Nama Pasukan | Base Damage (Lv. 1) | Max Damage (Lv. 5) | Housing Space |
| :-: | :--- | :-: | :-: | :-: |
| 1 | Barbarian | 9.0 | 18.66 | 1 |
| 2 | Archer | 8.0 | 16.59 | 1 |
| 3 | Giant | 12.0 | 24.88 | 5 |
| 4 | Dragon | 140.0 | 290.30 | 20 |
| 5 | P.E.K.K.A | 260.0 | 539.14 | 25 |
| 6 | Electro Dragon | 910.0 | 1886.98 | 30 |

---

## Struktur Data yang Digunakan
1. **Queue (*Single Linked List* dengan pointer `head` dan `tail`) — *Barracks***
   * Memodelkan antrean pesanan pelatihan pasukan secara dinamis menggunakan prinsip FIFO (*First-In, First-Out*).
   * Menggunakan `QueueNode` untuk menyimpan data pesanan (`troopId`, `troopName`, `quantity`, `totalSpace`, `next`) dan `BarracksQueue` untuk mengelola `head`, `tail`, `count`, serta `queuedSpace`.
2. **Binary Search Tree (BST) — *Katalog & Army Camp***
   * Menyimpan data master sekaligus jumlah unit pasukan siap tempur secara terpusat berdasarkan kunci unik `id`.
   * Data awal disisipkan dengan urutan seimbang (**`3, 1, 2, 5, 4, 6`**) agar struktur pohon tetap seimbang (*balanced*) dan menghindari terbentuknya pohon miring (*right-skewed tree*).
   * Memanfaatkan **In-Order Traversal** untuk menampilkan katalog dan rangkuman *Army Camp* secara terurut berdasarkan ID, serta **Post-Order Traversal** untuk menghitung total *damage* serangan dan membebaskan memori saat program ditutup.

---

## Struktur File Proyek
1. **`CoC.h`** — File *header* yang berisi konstanta global (`MAX_LEVEL`, `MAX_CAMP_CAPACITY`), definisi tipe data (`struct` & `typedef` pointer), dan prototipe seluruh fungsi.
2. **`CoC.cpp`** — File implementasi yang berisi logika lengkap operasi primitif *Queue*, operasi dan *traversal* *BST*, serta mekanik utama simulasi.
3. **`main.cpp`** — File utama yang menjalankan antarmuka menu interaktif (`Menu 0–6`), menampilkan status kapasitas dan *damage* secara *real-time*, serta menangani pembersihan memori akhir.
4. **`ArmyTrainingSimulator.cbp`** — File konfigurasi proyek agar seluruh kode sumber dapat langsung dibuka dan dikompilasi di **Code::Blocks**.

---

## Rincian Fungsi & Prosedur per File

### 1. `CoC.h` (Deklarasi Struktur Data & Konstanta)
* **Konstanta Global:** `MAX_LEVEL = 5` dan `MAX_CAMP_CAPACITY = 150`.
* **ADT Queue (`QueueNode` & `BarracksQueue`):** Menyimpan informasi pesanan pelatihan (`troopId`, `troopName`, `quantity`, `totalSpace`, `next`) serta penunjuk ujung antrean (`head`, `tail`, `count`, `queuedSpace`).
* **ADT BST (`TroopNode`):** Menyimpan atribut setiap jenis pasukan (`id`, `name`, `level`, `currentDamage`, `housingSpace`, `quantityInCamp`) serta tautan cabang `left` dan `right`.

### 2. `CoC.cpp` (Implementasi Logika Program)
* **Operasi Primitif Queue (*Barracks*):** `initQueue`, `isQueueEmpty`, `allocateQueueNode`, `enqueue`, `dequeue`, dan `showQueue`.
* **Operasi Primitif & Traversal BST (*Army Camp*):** `allocateTroopNode`, `insertTroopTree`, `searchTroopTree`, `initDefaultTroops`, `showTroopCatalog` (*In-Order*), `showArmyCampSummary` (*In-Order*), `calculateAllArmyDamage` (*Post-Order*), `resetArmyQuantities`, dan `destroyTree` (*Post-Order*).
* **Mekanik Utama Simulasi:** `getRemainingSpace`, `trainTroop`, `finishAllTraining`, `upgradeTroop`, dan `attackAll`.

### 3. `main.cpp` (Alur Menu Interaktif)
Program berjalan dalam perulangan `do-while` yang menampilkan status terkini (*Army Camp*, *Antrean*, *Sisa Slot*, dan *Total Damage*) beserta 7 pilihan menu:
* **Menu 1 — Latih Pasukan:** Menampilkan katalog dari BST, menerima input `ID Troops` dan `Jumlah Pasukan`, lalu memvalidasi kapasitas dan memasukkannya ke antrean (`trainTroop`).
* **Menu 2 — Lihat Antrean Barracks:** Menampilkan daftar pesanan yang sedang mengantre (`showQueue`).
* **Menu 3 — Selesaikan Semua Antrean:** Memindahkan seluruh antrean dari *Barracks* ke *Army Camp* (`finishAllTraining`).
* **Menu 4 — Lihat Rangkuman Army Camp:** Menampilkan rincian pasukan yang siap tempur (`showArmyCampSummary`).
* **Menu 5 — Upgrade Level Pasukan:** Menampilkan katalog, membaca `ID Troops`, lalu meningkatkan level dan *damage* pasukan (`upgradeTroop`).
* **Menu 6 — Serang dengan Semua Pasukan:** Mengerahkan seluruh pasukan di *Army Camp* dan mengakumulasi total *damage* (`attackAll`).
* **Menu 0 — Keluar:** Membersihkan seluruh memori BST (`destroyTree`) serta sisa node di antrean (`dequeue` + `delete`), lalu menghentikan program.

---

## Cara Menjalankan Program

### Menggunakan Code::Blocks
1. Pastikan seluruh file (`CoC.h`, `CoC.cpp`, `main.cpp`, dan `ArmyTrainingSimulator.cbp`) berada dalam satu folder yang sama.
2. Buka file **`ArmyTrainingSimulator.cbp`** di aplikasi **Code::Blocks**.
3. Tekan tombol **F9** (atau pilih menu **Build -> Build and run**).

### Menggunakan Terminal (g++)
```bash
g++ -std=c++11 main.cpp CoC.cpp -o ArmyTrainingSimulator
./ArmyTrainingSimulator
```
*(Untuk pengguna Windows Command Prompt / PowerShell, jalankan `ArmyTrainingSimulator.exe` setelah proses kompilasi selesai).*
