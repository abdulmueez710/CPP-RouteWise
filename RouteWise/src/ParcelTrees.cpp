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

// --------------------- ParcelAVL (RW-302) ---------------------

ParcelAVL::ParcelAVL()
    : root(nullptr), nodeCount(0), llRotations(0),
      rrRotations(0), lrRotations(0), rlRotations(0) {}

ParcelAVL::~ParcelAVL()
{
    clear();
}

int ParcelAVL::nodeHeight(TreeNode *node) const
{
    return (node == nullptr) ? 0 : node->height;
}

int ParcelAVL::getBalance(TreeNode *node) const
{
    return (node == nullptr) ? 0 : nodeHeight(node->leftChild) - nodeHeight(node->rightChild);
}

int ParcelAVL::maxInt(int a, int b) const
{
    return (a > b) ? a : b;
}

void ParcelAVL::updateHeight(TreeNode *node)
{
    if (node != nullptr)
    {
        node->height = 1 + maxInt(nodeHeight(node->leftChild), nodeHeight(node->rightChild));
    }
}

TreeNode *ParcelAVL::rotateRight(TreeNode *y)
{
    TreeNode *x = y->leftChild;
    TreeNode *t2 = x->rightChild;

    x->rightChild = y;
    y->leftChild = t2;

    updateHeight(y);
    updateHeight(x);
    return x;
}

TreeNode *ParcelAVL::rotateLeft(TreeNode *x)
{
    TreeNode *y = x->rightChild;
    TreeNode *t2 = y->leftChild;

    y->leftChild = x;
    x->rightChild = t2;

    updateHeight(x);
    updateHeight(y);
    return y;
}

TreeNode *ParcelAVL::insertHelper(TreeNode *node, Parcel *parcel, bool &inserted)
{
    if (node == nullptr)
    {
        inserted = true;
        return new TreeNode(parcel);
    }

    if (parcel->parcelId < node->parcel->parcelId)
    {
        node->leftChild = insertHelper(node->leftChild, parcel, inserted);
    }
    else if (parcel->parcelId > node->parcel->parcelId)
    {
        node->rightChild = insertHelper(node->rightChild, parcel, inserted);
    }
    else
    {
        node->parcel = parcel;
        inserted = false;
        return node;
    }

    updateHeight(node);
    int balance = getBalance(node);

    // LL Case
    if (balance > 1 && parcel->parcelId < node->leftChild->parcel->parcelId)
    {
        llRotations++;
        return rotateRight(node);
    }

    // RR Case
    if (balance < -1 && parcel->parcelId > node->rightChild->parcel->parcelId)
    {
        rrRotations++;
        return rotateLeft(node);
    }

    // LR Case
    if (balance > 1 && parcel->parcelId > node->leftChild->parcel->parcelId)
    {
        lrRotations++;
        node->leftChild = rotateLeft(node->leftChild);
        return rotateRight(node);
    }

    // RL Case
    if (balance < -1 && parcel->parcelId < node->rightChild->parcel->parcelId)
    {
        rlRotations++;
        node->rightChild = rotateRight(node->rightChild);
        return rotateLeft(node);
    }

    return node;
}

bool ParcelAVL::insert(Parcel *parcel)
{
    if (parcel == nullptr)
    {
        return false;
    }
    bool inserted = false;
    root = insertHelper(root, parcel, inserted);
    if (inserted)
    {
        nodeCount++;
    }
    return inserted;
}

TreeNode *ParcelAVL::findMinNode(TreeNode *node) const
{
    TreeNode *current = node;
    while (current != nullptr && current->leftChild != nullptr)
    {
        current = current->leftChild;
    }
    return current;
}

TreeNode *ParcelAVL::removeHelper(TreeNode *node, int parcelId, bool &removed)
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
        if (node->leftChild == nullptr || node->rightChild == nullptr)
        {
            TreeNode *child = (node->leftChild != nullptr) ? node->leftChild : node->rightChild;
            delete node;
            return child;
        }
        TreeNode *successor = findMinNode(node->rightChild);
        node->parcel = successor->parcel;
        bool dummyRemoved = false;
        node->rightChild = removeHelper(node->rightChild, successor->parcel->parcelId, dummyRemoved);
    }

    updateHeight(node);
    int balance = getBalance(node);

    // LL Case
    if (balance > 1 && getBalance(node->leftChild) >= 0)
    {
        llRotations++;
        return rotateRight(node);
    }
    // LR Case
    if (balance > 1 && getBalance(node->leftChild) < 0)
    {
        lrRotations++;
        node->leftChild = rotateLeft(node->leftChild);
        return rotateRight(node);
    }
    // RR Case
    if (balance < -1 && getBalance(node->rightChild) <= 0)
    {
        rrRotations++;
        return rotateLeft(node);
    }
    // RL Case
    if (balance < -1 && getBalance(node->rightChild) > 0)
    {
        rlRotations++;
        node->rightChild = rotateRight(node->rightChild);
        return rotateLeft(node);
    }

    return node;
}

bool ParcelAVL::remove(int parcelId)
{
    bool removed = false;
    root = removeHelper(root, parcelId, removed);
    if (removed)
    {
        nodeCount--;
    }
    return removed;
}

Parcel *ParcelAVL::search(int parcelId, int &comparisonsOut) const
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

void ParcelAVL::inOrderHelper(TreeNode *node) const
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

void ParcelAVL::displayInOrder() const
{
    inOrderHelper(root);
}

int ParcelAVL::getHeight() const
{
    return nodeHeight(root);
}

int ParcelAVL::getNodeCount() const
{
    return nodeCount;
}

int ParcelAVL::getTotalRotations() const
{
    return llRotations + rrRotations + lrRotations + rlRotations;
}

int ParcelAVL::getLLRotations() const
{
    return llRotations;
}

int ParcelAVL::getRRRotations() const
{
    return rrRotations;
}

int ParcelAVL::getLRRotations() const
{
    return lrRotations;
}

int ParcelAVL::getRLRotations() const
{
    return rlRotations;
}

void ParcelAVL::destroyTree(TreeNode *node)
{
    if (node == nullptr)
    {
        return;
    }
    destroyTree(node->leftChild);
    destroyTree(node->rightChild);
    delete node;
}

void ParcelAVL::clear()
{
    destroyTree(root);
    root = nullptr;
    nodeCount = 0;
    llRotations = 0;
    rrRotations = 0;
    lrRotations = 0;
    rlRotations = 0;
}

// --------------------- ParcelTrees (RW-303) ---------------------

ParcelTrees::ParcelTrees() {}

ParcelTrees::~ParcelTrees()
{
    clear();
}

void ParcelTrees::insertParcel(Parcel *parcel)
{
    bst.insert(parcel);
    avl.insert(parcel);
}

bool ParcelTrees::removeParcel(int parcelId)
{
    bool removedBST = bst.remove(parcelId);
    bool removedAVL = avl.remove(parcelId);
    return removedBST || removedAVL;
}

Parcel *ParcelTrees::searchBST(int parcelId, int &comparisonsOut) const
{
    return bst.search(parcelId, comparisonsOut);
}

Parcel *ParcelTrees::searchAVL(int parcelId, int &comparisonsOut) const
{
    return avl.search(parcelId, comparisonsOut);
}

void ParcelTrees::searchAndCompare(int parcelId) const
{
    int bstComps = 0;
    int avlComps = 0;
    Parcel *bstResult = bst.search(parcelId, bstComps);
    Parcel *avlResult = avl.search(parcelId, avlComps);

    cout << "\n  --- BST vs AVL Search Result for Parcel #" << parcelId << " ---" << endl;
    if (avlResult != nullptr)
    {
        avlResult->displayDetailed();
    }
    else if (bstResult != nullptr)
    {
        bstResult->displayDetailed();
    }
    else
    {
        cout << "  Parcel #" << parcelId << " not found in trees." << endl;
    }
    cout << "  BST Comparisons Made : " << bstComps << " (Tree Height: " << bst.getHeight() << ")" << endl;
    cout << "  AVL Comparisons Made : " << avlComps << " (Tree Height: " << avl.getHeight() << ")" << endl;
}

void ParcelTrees::displaySortedParcels() const
{
    cout << "\n  --- All Parcels Sorted by ID (AVL In-Order Traversal) [" << avl.getNodeCount() << "] ---" << endl;
    if (avl.getNodeCount() == 0)
    {
        cout << "  (No parcels indexed)" << endl;
        return;
    }
    cout << "  " << left
         << setw(8) << "ID"
         << setw(9) << "Sender"
         << setw(10) << "Receiver"
         << setw(8) << "From"
         << setw(8) << "To"
         << setw(9) << "Weight"
         << setw(14) << "Priority"
         << setw(17) << "Status"
         << "Sequence" << endl;
    cout << "  " << string(90, '-') << endl;
    avl.displayInOrder();
}

// =========================================================
// Team Member: Member 3 (Task ID: RW-303)
// Responsibility: Benchmarks height, rotation overhead, and search steps (BST vs AVL)
// Integrated In: RouteWiseSystem::compareTrees
// =========================================================
void ParcelTrees::displayComparisonReport(const DynamicArray<Parcel *> &allParcels) const
{
    int totalBstSteps = 0;
    int totalAvlSteps = 0;
    int totalChecked = allParcels.size();

    for (int i = 0; i < totalChecked; i++)
    {
        int bSteps = 0;
        int aSteps = 0;
        bst.search(allParcels[i]->parcelId, bSteps);
        avl.search(allParcels[i]->parcelId, aSteps);
        totalBstSteps += bSteps;
        totalAvlSteps += aSteps;
    }

    double avgBst = (totalChecked > 0) ? (static_cast<double>(totalBstSteps) / totalChecked) : 0.0;
    double avgAvl = (totalChecked > 0) ? (static_cast<double>(totalAvlSteps) / totalChecked) : 0.0;

    cout << "\n  ========================================================" << endl;
    cout << "         BST vs. AVL Tree Performance Comparison" << endl;
    cout << "  ========================================================" << endl;
    cout << "  " << left << setw(28) << "Metric" << setw(15) << "BST" << "AVL Tree" << endl;
    cout << "  " << string(56, '-') << endl;
    cout << "  " << left << setw(28) << "Indexed Nodes" << setw(15) << bst.getNodeCount() << avl.getNodeCount() << endl;
    cout << "  " << left << setw(28) << "Tree Height" << setw(15) << bst.getHeight() << avl.getHeight() << endl;
    cout << "  " << left << setw(28) << "Total Search Steps (All)" << setw(15) << totalBstSteps << totalAvlSteps << endl;
    cout << "  " << left << setw(28) << "Avg Comparisons / Search"
         << setw(15) << fixed << setprecision(2) << avgBst
         << fixed << setprecision(2) << avgAvl << endl;
    cout << "  " << string(56, '-') << endl;
    cout << "  AVL Rotations Performed : " << avl.getTotalRotations()
         << " (LL: " << avl.getLLRotations()
         << ", RR: " << avl.getRRRotations()
         << ", LR: " << avl.getLRRotations()
         << ", RL: " << avl.getRLRotations() << ")" << endl;

    if (bst.getHeight() > avl.getHeight())
    {
        cout << "  Insight: Sorted/ordered parcel IDs skewed BST to height " << bst.getHeight()
             << ", whereas AVL kept height balanced at " << avl.getHeight() << "." << endl;
    }
}

int ParcelTrees::getBSTHeight() const
{
    return bst.getHeight();
}

int ParcelTrees::getAVLHeight() const
{
    return avl.getHeight();
}

int ParcelTrees::getNodeCount() const
{
    return avl.getNodeCount();
}

int ParcelTrees::getTotalRotations() const
{
    return avl.getTotalRotations();
}

void ParcelTrees::clear()
{
    bst.clear();
    avl.clear();
}
