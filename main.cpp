/*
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
        cout << endl << "===============================================================" << endl;
        cout << "           CLASH OF CLANS: ARMY TRAINING SIMULATOR             " << endl;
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
}
