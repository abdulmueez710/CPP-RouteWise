#ifndef PARCEL_TREES_H
#define PARCEL_TREES_H

#include <iostream>
#include <iomanip>
#include "Models.h"
#include "DynamicArray.h"

using namespace std;

struct TreeNode
{
    Parcel *parcel;
    TreeNode *leftChild;
    TreeNode *rightChild;
    int height;

    TreeNode(Parcel *p)
        : parcel(p), leftChild(nullptr), rightChild(nullptr), height(1) {}
};

class ParcelBST
{
private:
    TreeNode *root;
    int nodeCount;

    TreeNode *removeHelper(TreeNode *node, int parcelId, bool &removed);
    TreeNode *findMinNode(TreeNode *node) const;
    int getHeightHelper(TreeNode *node) const;
    void inOrderHelper(TreeNode *node) const;
    void destroyTree(TreeNode *node);

public:
    ParcelBST();
    ParcelBST(const ParcelBST &other) = delete;
    ParcelBST &operator=(const ParcelBST &other) = delete;
    ~ParcelBST();

    bool insert(Parcel *parcel);
    Parcel *search(int parcelId, int &comparisonsOut) const;
    bool remove(int parcelId);
    void displayInOrder() const;

    int getHeight() const;
    int getNodeCount() const;
    void clear();
};

class ParcelAVL
{
private:
    TreeNode *root;
    int nodeCount;
    int llRotations;
    int rrRotations;
    int lrRotations;
    int rlRotations;

    int nodeHeight(TreeNode *node) const;
    int getBalance(TreeNode *node) const;
    int maxInt(int a, int b) const;
    void updateHeight(TreeNode *node);

    TreeNode *rotateRight(TreeNode *y);
    TreeNode *rotateLeft(TreeNode *x);
    TreeNode *insertHelper(TreeNode *node, Parcel *parcel, bool &inserted);
    TreeNode *removeHelper(TreeNode *node, int parcelId, bool &removed);
    TreeNode *findMinNode(TreeNode *node) const;
    void inOrderHelper(TreeNode *node) const;
    void destroyTree(TreeNode *node);

public:
    ParcelAVL();
    ParcelAVL(const ParcelAVL &other) = delete;
    ParcelAVL &operator=(const ParcelAVL &other) = delete;
    ~ParcelAVL();

    bool insert(Parcel *parcel);
    Parcel *search(int parcelId, int &comparisonsOut) const;
    bool remove(int parcelId);
    void displayInOrder() const;

    int getHeight() const;
    int getNodeCount() const;
    int getTotalRotations() const;
    int getLLRotations() const;
    int getRRRotations() const;
    int getLRRotations() const;
    int getRLRotations() const;
    void clear();
};

class ParcelTrees
{
private:
    ParcelBST bst;
    ParcelAVL avl;

public:
    ParcelTrees();
    ~ParcelTrees();

    void insertParcel(Parcel *parcel);
    bool removeParcel(int parcelId);
    Parcel *searchBST(int parcelId, int &comparisonsOut) const;
    Parcel *searchAVL(int parcelId, int &comparisonsOut) const;

    void searchAndCompare(int parcelId) const;
    void displaySortedParcels() const;
    void displayComparisonReport(const DynamicArray<Parcel *> &allParcels) const;

    int getBSTHeight() const;
    int getAVLHeight() const;
    int getNodeCount() const;
    int getTotalRotations() const;
    void clear();
};

#endif
