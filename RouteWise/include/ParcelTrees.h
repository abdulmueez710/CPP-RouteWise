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

#endif
