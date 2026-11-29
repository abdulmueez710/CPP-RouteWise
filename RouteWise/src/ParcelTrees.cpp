#include "../include/ParcelTrees.h"

using namespace std;

// --------------------- ParcelBST (RW-301) ---------------------

ParcelBST::ParcelBST() : root(nullptr), nodeCount(0) {}

ParcelBST::~ParcelBST()
{
    clear();
}

bool ParcelBST::insert(Parcel *parcel)
{
    if (parcel == nullptr)
    {
        return false;
    }
    if (root == nullptr)
    {
        root = new TreeNode(parcel);
        nodeCount++;
        return true;
    }

    TreeNode *current = root;
    while (current != nullptr)
    {
        if (parcel->parcelId == current->parcel->parcelId)
        {
            current->parcel = parcel;
            return false;
        }
        else if (parcel->parcelId < current->parcel->parcelId)
        {
            if (current->leftChild == nullptr)
            {
                current->leftChild = new TreeNode(parcel);
                nodeCount++;
                return true;
            }
            current = current->leftChild;
        }
        else
        {
            if (current->rightChild == nullptr)
            {
                current->rightChild = new TreeNode(parcel);
                nodeCount++;
                return true;
            }
            current = current->rightChild;
        }
    }
    return false;
}

Parcel *ParcelBST::search(int parcelId, int &comparisonsOut) const
{
    comparisonsOut = 0;
    TreeNode *current = root;
    while (current != nullptr)
    {
        comparisonsOut++;
        if (parcelId == current->parcel->parcelId)
        {
            return current->parcel;
        }
        else if (parcelId < current->parcel->parcelId)
        {
            current = current->leftChild;
        }
        else
        {
            current = current->rightChild;
        }
    }
    return nullptr;
}

TreeNode *ParcelBST::findMinNode(TreeNode *node) const
{
    TreeNode *current = node;
    while (current != nullptr && current->leftChild != nullptr)
    {
        current = current->leftChild;
    }
    return current;
}

TreeNode *ParcelBST::removeHelper(TreeNode *node, int parcelId, bool &removed)
{
    if (node == nullptr)
    {
        return nullptr;
    }
    if (parcelId < node->parcel->parcelId)
    {
        node->leftChild = removeHelper(node->leftChild, parcelId, removed);
    }
    else if (parcelId > node->parcel->parcelId)
    {
        node->rightChild = removeHelper(node->rightChild, parcelId, removed);
    }
    else
    {
        removed = true;
        if (node->leftChild == nullptr)
        {
            TreeNode *rightSub = node->rightChild;
            delete node;
            return rightSub;
        }
        else if (node->rightChild == nullptr)
        {
            TreeNode *leftSub = node->leftChild;
            delete node;
            return leftSub;
        }
        TreeNode *successor = findMinNode(node->rightChild);
        node->parcel = successor->parcel;
        bool dummyRemoved = false;
        node->rightChild = removeHelper(node->rightChild, successor->parcel->parcelId, dummyRemoved);
    }
    return node;
}

bool ParcelBST::remove(int parcelId)
{
    bool removed = false;
    root = removeHelper(root, parcelId, removed);
    if (removed)
    {
        nodeCount--;
    }
    return removed;
}

int ParcelBST::getHeightHelper(TreeNode *node) const
{
    if (node == nullptr)
    {
        return 0;
    }
    int leftH = getHeightHelper(node->leftChild);
    int rightH = getHeightHelper(node->rightChild);
    return (leftH > rightH ? leftH : rightH) + 1;
}

int ParcelBST::getHeight() const
{
    return getHeightHelper(root);
}

int ParcelBST::getNodeCount() const
{
    return nodeCount;
}

void ParcelBST::inOrderHelper(TreeNode *node) const
{
    if (node == nullptr)
    {
        return;
    }
    inOrderHelper(node->leftChild);
    if (node->parcel != nullptr)
    {
        cout << "  ";
        node->parcel->displaySummaryRow();
    }
    inOrderHelper(node->rightChild);
}

void ParcelBST::displayInOrder() const
{
    inOrderHelper(root);
}

void ParcelBST::destroyTree(TreeNode *node)
{
    if (node == nullptr)
    {
        return;
    }
    destroyTree(node->leftChild);
    destroyTree(node->rightChild);
    delete node;
}

void ParcelBST::clear()
{
    destroyTree(root);
    root = nullptr;
    nodeCount = 0;
}
