#ifndef CoC_H_INCLUDED
#define CoC_H_INCLUDED

#include <iostream>
using namespace std;

const int MAX_LEVEL = 5;
const int MAX_CAMP_CAPACITY = 150;

typedef struct QueueNode *address;

struct QueueNode {
    int troopId;
    string troopName;
    int quantity;
    int totalSpace;
    address next;
};

struct BarracksQueue {
    address head;
    address tail;
    int count;
    int queuedSpace;
};

typedef struct TroopNode *adrTroop;

struct TroopNode {
    int id;
    string name;
    int level;
    float currentDamage;
    int housingSpace;
    int quantityInCamp;
    adrTroop left;
    adrTroop right;
};

void initQueue(BarracksQueue &Q);
bool isQueueEmpty(BarracksQueue Q);
address allocateQueueNode(int troopId, string troopName, int quantity, int totalSpace);
void enqueue(BarracksQueue &Q, address P);
void dequeue(BarracksQueue &Q, address &P);
void showQueue(BarracksQueue Q);

adrTroop allocateTroopNode(int id, string name, float baseDamage, int housingSpace);
void insertTroopTree(adrTroop &root, adrTroop P);
adrTroop searchTroopTree(adrTroop root, int id);
void initDefaultTroops(adrTroop &root);
void showTroopCatalog(adrTroop root);
void showArmyCampSummary(adrTroop root, bool &hasTroops);
float calculateAllArmyDamage(adrTroop root);
void resetArmyQuantities(adrTroop root);
void destroyTree(adrTroop &root);

int getRemainingSpace(int usedCampSpace, BarracksQueue Q);
void trainTroop(BarracksQueue &Q, adrTroop armyRoot, int troopId, int qty, int usedCampSpace);
void finishAllTraining(BarracksQueue &Q, adrTroop armyRoot, int &usedCampSpace);
void upgradeTroop(adrTroop armyRoot, int id);
void attackAll(adrTroop armyRoot, int &usedCampSpace, float &totalDamage);

#endif
