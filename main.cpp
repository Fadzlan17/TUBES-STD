#include <iostream>
#include "CoC.h"

using namespace std;

int main() {
    BarracksQueue barracks;
    initQueue(barracks);

    adrTroop troopTree = nullptr;
    initDefaultTroops(troopTree);

    int usedCampSpace = 0;
    float totalDamage = 0.0;
    int choice;

    do {
        int remainingSpace = getRemainingSpace(usedCampSpace, barracks);
        cout << endl << "===============================================================" << endl;
        cout << "           CLASH OF CLANS: ARMY TRAINING SIMULATOR             " << endl;
        cout << "  Army Camp: " << usedCampSpace << "/" << MAX_CAMP_CAPACITY
             << " | Antrean: " << barracks.queuedSpace
             << " | Sisa Slot: " << remainingSpace << endl;
        cout << "  Total Damage Serangan: " << totalDamage << endl;
        cout << "===============================================================" << endl;
        cout << "1. Latih Pasukan (Enqueue ke Barracks)" << endl;
        cout << "2. Lihat Antrean Barracks" << endl;
        cout << "3. Selesaikan Semua Antrean (Dequeue Semua -> Army Camp)" << endl;
        cout << "4. Lihat Rangkuman Army Camp" << endl;
        cout << "5. Upgrade Level Pasukan (Cari ID | +20% Damage)" << endl;
        cout << "6. Serang dengan Semua Pasukan (Habiskan Army Camp)" << endl;
        cout << "0. Keluar" << endl;
        cout << "===============================================================" << endl;
        cout << "Pilih menu: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                if (remainingSpace <= 0) {
                    cout << ">> Antrean penuh! Sisa slot capacity Army Camp sudah 0." << endl;
                    break;
                }
                cout << endl << "=== DAFTAR TROOPS (Sisa Slot Capacity: " << remainingSpace << ") ===" << endl;
                showTroopCatalog(troopTree);
                int id, qty;
                cout << "Masukkan ID Troops: ";
                cin >> id;
                cout << "Masukkan Jumlah Pasukan: ";
                cin >> qty;
                trainTroop(barracks, troopTree, id, qty, usedCampSpace);
                break;
            }
            case 2:
                showQueue(barracks);
                break;
            case 3:
                finishAllTraining(barracks, troopTree, usedCampSpace);
                break;
            case 4: {
                cout << endl << "=== RANGKUMAN ARMY CAMP (" << usedCampSpace << "/" << MAX_CAMP_CAPACITY << ") ===" << endl;
                bool hasTroops = false;
                showArmyCampSummary(troopTree, hasTroops);
                if (!hasTroops) {
                    cout << "  (Army Camp kosong)" << endl;
                }
                break;
            }
            case 5: {
                cout << endl << "=== DAFTAR TROOPS ===" << endl;
                showTroopCatalog(troopTree);
                int id;
                cout << "Masukkan ID Troops yang ingin di-upgrade: ";
                cin >> id;
                upgradeTroop(troopTree, id);
                break;
            }
            case 6:
                attackAll(troopTree, usedCampSpace, totalDamage);
                break;
            case 0:
                destroyTree(troopTree);
                while (!isQueueEmpty(barracks)) {
                    address temp;
                    dequeue(barracks, temp);
                    delete temp;
                }
                cout << "Keluar dari simulasi..." << endl;
                break;
            default:
                cout << "Pilihan tidak valid!" << endl;
        }
    } while (choice != 0);

    return 0;
}
