#include <iostream>
#include "CoC.h"

using namespace std;

void initQueue(BarracksQueue &Q) {
    Q.head = nullptr;
    Q.tail = nullptr;
    Q.count = 0;
    Q.queuedSpace = 0;
}

bool isQueueEmpty(BarracksQueue Q) {
    return Q.head == nullptr;
}

address allocateQueueNode(int troopId, string troopName, int quantity, int totalSpace) {
    address P = new QueueNode;
    P->troopId = troopId;
    P->troopName = troopName;
    P->quantity = quantity;
    P->totalSpace = totalSpace;
    P->next = nullptr;
    return P;
}

void enqueue(BarracksQueue &Q, address P) {
    if (isQueueEmpty(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        Q.tail->next = P;
        Q.tail = P;
    }
    Q.count++;
    Q.queuedSpace += P->totalSpace;
}

void dequeue(BarracksQueue &Q, address &P) {
    if (isQueueEmpty(Q)) {
        P = nullptr;
        return;
    }
    P = Q.head;
    Q.head = Q.head->next;
    if (Q.head == nullptr) {
        Q.tail = nullptr;
    }
    P->next = nullptr;
    Q.count--;
    Q.queuedSpace -= P->totalSpace;
}

void showQueue(BarracksQueue Q) {
    cout << endl << "=== ANTREAN BARRACKS (Total Bobot Antrean: " << Q.queuedSpace << ") ===" << endl;
    if (isQueueEmpty(Q)) {
        cout << "  (Antrean kosong / NIL)" << endl;
        return;
    }
    address curr = Q.head;
    int pos = 1;
    while (curr != nullptr) {
        cout << "  " << pos++ << ". [ID: " << curr->troopId << "] "
             << curr->troopName << " x" << curr->quantity
             << " (Total Bobot: " << curr->totalSpace << ")";
        if (curr == Q.head) cout << "  <-- (Head)";
        cout << endl;
        curr = curr->next;
    }
}

adrTroop allocateTroopNode(int id, string name, float baseDamage, int housingSpace) {
    adrTroop P = new TroopNode;
    P->id = id;
    P->name = name;
    P->level = 1;
    P->currentDamage = baseDamage;
    P->housingSpace = housingSpace;
    P->quantityInCamp = 0;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

void insertTroopTree(adrTroop &root, adrTroop P) {
    if (root == nullptr) {
        root = P;
    } else if (P->id < root->id) {
        insertTroopTree(root->left, P);
    } else if (P->id > root->id) {
        insertTroopTree(root->right, P);
    }
}

adrTroop searchTroopTree(adrTroop root, int id) {
    if (root == nullptr || root->id == id) {
        return root;
    }
    if (id < root->id) {
        return searchTroopTree(root->left, id);
    }
    return searchTroopTree(root->right, id);
}

void initDefaultTroops(adrTroop &root) {
    insertTroopTree(root, allocateTroopNode(1, "Barbarian", 9.0, 1));
    insertTroopTree(root, allocateTroopNode(2, "Archer", 8.0, 1));
    insertTroopTree(root, allocateTroopNode(3, "Giant", 12.0, 5));
    insertTroopTree(root, allocateTroopNode(4, "Dragon", 140.0, 20));
    insertTroopTree(root, allocateTroopNode(5, "P.E.K.K.A", 260.0, 25));
    insertTroopTree(root, allocateTroopNode(6, "Electro Dragon", 910.0, 30));
}

void showTroopCatalog(adrTroop root) {
    if (root == nullptr) return;
    showTroopCatalog(root->left);
    cout << "  ID: " << root->id << " | Nama: " << root->name
         << " | Lv." << root->level
         << " | Damage: " << root->currentDamage
         << " | Housing Space: " << root->housingSpace << endl;
    showTroopCatalog(root->right);
}

void showArmyCampSummary(adrTroop root, bool &hasTroops) {
    if (root == nullptr) return;
    showArmyCampSummary(root->left, hasTroops);
    if (root->quantityInCamp > 0) {
        hasTroops = true;
        cout << "  - " << root->name
             << " | Jumlah: " << root->quantityInCamp
             << " | Lv." << root->level
             << " | Damage/unit: " << root->currentDamage
             << " | Total Damage: " << (root->currentDamage * root->quantityInCamp) << endl;
    }
    showArmyCampSummary(root->right, hasTroops);
}

float calculateAllArmyDamage(adrTroop root) {
    if (root == nullptr) return 0.0;
    float leftDmg = calculateAllArmyDamage(root->left);
    float rightDmg = calculateAllArmyDamage(root->right);
    return leftDmg + rightDmg + (root->currentDamage * root->quantityInCamp);
}

void resetArmyQuantities(adrTroop root) {
    if (root == nullptr) return;
    resetArmyQuantities(root->left);
    root->quantityInCamp = 0;
    resetArmyQuantities(root->right);
}

void destroyTree(adrTroop &root) {
    if (root == nullptr) return;
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
    root = nullptr;
}

int getRemainingSpace(int usedCampSpace, BarracksQueue Q) {
    return MAX_CAMP_CAPACITY - usedCampSpace - Q.queuedSpace;
}

void trainTroop(BarracksQueue &Q, adrTroop armyRoot, int troopId, int qty, int usedCampSpace) {
    int remainingSpace = getRemainingSpace(usedCampSpace, Q);
    if (remainingSpace <= 0) {
        cout << ">> [PENUH] Slot capacity Army Camp sudah 0! Selesaikan antrean atau serang terlebih dahulu." << endl;
        return;
    }
    if (qty <= 0) {
        cout << ">> Jumlah pasukan harus lebih dari 0!" << endl;
        return;
    }

    adrTroop target = searchTroopTree(armyRoot, troopId);
    if (target == nullptr) {
        cout << ">> Troops dengan ID " << troopId << " tidak ditemukan!" << endl;
        return;
    }

    int neededSpace = target->housingSpace * qty;
    if (neededSpace > remainingSpace) {
        cout << ">> [GAGAL] Sisa slot capacity (" << remainingSpace
             << ") tidak cukup untuk " << target->name << " x" << qty
             << " (butuh " << neededSpace << " housing space)." << endl;
        return;
    }

    address P = allocateQueueNode(target->id, target->name, qty, neededSpace);
    enqueue(Q, P);
    cout << ">> " << target->name << " x" << qty << " (Total Bobot: " << neededSpace
         << ") masuk antrean. Sisa slot capacity: " << getRemainingSpace(usedCampSpace, Q) << "." << endl;
}

void finishAllTraining(BarracksQueue &Q, adrTroop armyRoot, int &usedCampSpace) {
    if (isQueueEmpty(Q)) {
        cout << ">> Antrean Barracks sudah kosong (NIL)!" << endl;
        return;
    }

    int totalUnitsTrained = 0;
    while (!isQueueEmpty(Q)) {
        address P;
        dequeue(Q, P);
        adrTroop target = searchTroopTree(armyRoot, P->troopId);
        if (target != nullptr) {
            target->quantityInCamp += P->quantity;
            usedCampSpace += P->totalSpace;
            totalUnitsTrained += P->quantity;
        }
        delete P;
    }

    cout << ">> [SELESAI] Seluruh " << totalUnitsTrained
         << " unit pasukan dari antrean berhasil masuk ke Army Camp! Antrean sekarang NIL." << endl;
    cout << ">> Kapasitas Army Camp terpakai: " << usedCampSpace << "/" << MAX_CAMP_CAPACITY
         << " (Sisa slot: " << getRemainingSpace(usedCampSpace, Q) << ")." << endl;
}

void upgradeTroop(adrTroop armyRoot, int id) {
    adrTroop target = searchTroopTree(armyRoot, id);
    if (target == nullptr) {
        cout << ">> Troops dengan ID " << id << " tidak ditemukan." << endl;
        return;
    }
    if (target->level >= MAX_LEVEL) {
        cout << ">> " << target->name << " sudah mencapai level maksimal (Lv." << MAX_LEVEL << ")!" << endl;
        return;
    }

    float oldDmg = target->currentDamage;
    target->level++;
    target->currentDamage = target->currentDamage * 1.2;

    cout << ">> [ID: " << target->id << "] " << target->name
         << " naik ke Lv." << target->level
         << " (Damage/unit naik 20%: " << oldDmg << " -> " << target->currentDamage << ")." << endl;
}

void attackAll(adrTroop armyRoot, int &usedCampSpace, float &totalDamage) {
    if (usedCampSpace == 0) {
        cout << ">> Army Camp kosong! Tidak ada pasukan untuk menyerang." << endl;
        return;
    }

    float waveDamage = calculateAllArmyDamage(armyRoot);
    totalDamage += waveDamage;

    resetArmyQuantities(armyRoot);
    usedCampSpace = 0;

    cout << ">> [SERANGAN PENUH] Seluruh pasukan dikerahkan ke medan perang!" << endl;
    cout << ">> Damage serangan ini: " << waveDamage
         << " | Akumulasi Total Damage: " << totalDamage << endl;
    cout << ">> Semua pasukan gugur. Army Camp kembali kosong (0/" << MAX_CAMP_CAPACITY << "), level pasukan tetap tersimpan." << endl;
}
