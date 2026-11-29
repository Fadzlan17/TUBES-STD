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
}

void resetArmyQuantities(adrTroop root) {
}

void destroyTree(adrTroop &root) {
}

int getRemainingSpace(int usedCampSpace, BarracksQueue Q) {
}

void trainTroop(BarracksQueue &Q, adrTroop armyRoot, int troopId, int qty, int usedCampSpace) {
}

void finishAllTraining(BarracksQueue &Q, adrTroop armyRoot, int &usedCampSpace) {
}

void upgradeTroop(adrTroop armyRoot, int id) {
}

void attackAll(adrTroop armyRoot, int &usedCampSpace, float &totalDamage) {
}
