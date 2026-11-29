// Team Member: Member 2 (Task ID: RW-201..204)

#include "../include/DeliveryManager.h"

using namespace std;

DeliveryManager::DeliveryManager() {}

DeliveryManager::~DeliveryManager() {
    clear();
}

bool DeliveryManager::removeParcelFromNormalQueue(Parcel* target) {
    bool removed = false;
    Queue<Parcel*> tempQueue;
    while (!normalQueue.isEmpty()) {
        Parcel* current = nullptr;
        normalQueue.dequeue(current);
        if (!removed && current == target) {
            removed = true;
        }
        else {
            tempQueue.enqueue(current);
        }
    }
    normalQueue = tempQueue;
    return removed;
}

bool DeliveryManager::removeParcelFromUrgentHeap(Parcel* target) {
    bool removed = false;
    PriorityHeap<UrgentRequest> tempHeap;
    while (!urgentHeap.isEmpty()) {
        UrgentRequest current;
        urgentHeap.pop(current);
        if (!removed && current.parcel == target) {
            removed = true;
        }
        else {
            tempHeap.push(current);
        }
    }
    urgentHeap = tempHeap;
    return removed;
}

void DeliveryManager::prependToNormalQueue(Parcel* parcel) {
    Queue<Parcel*> tempQueue;
    tempQueue.enqueue(parcel);
    while (!normalQueue.isEmpty()) {
        Parcel* current = nullptr;
        normalQueue.dequeue(current);
        tempQueue.enqueue(current);
    }
    normalQueue = tempQueue;
}

// Task ID: RW-201 & RW-204

void DeliveryManager::scheduleParcel(Parcel* parcel, bool recordUndo) {
    if (parcel == nullptr) {
        return;
    }
    string prevStatus = parcel->status;

    if (parcel->isUrgent()) {
        parcel->status = "Queued (Urgent)";
        urgentHeap.push(UrgentRequest(parcel, parcel->priority, parcel->arrivalSequence));
        if (recordUndo) {
            undoStack.push(UndoRecord(
                UNDO_SCHEDULE_URGENT,
                parcel,
                prevStatus,
                parcel->status,
                "Scheduled urgent parcel #" + to_string(parcel->parcelId)
            ));
        }
    }
    else {
        parcel->status = "Queued (Normal)";
        normalQueue.enqueue(parcel);
        if (recordUndo) {
            undoStack.push(UndoRecord(
                UNDO_SCHEDULE_NORMAL,
                parcel,
                prevStatus,
                parcel->status,
                "Scheduled normal parcel #" + to_string(parcel->parcelId)
            ));
        }
    }
}

void DeliveryManager::loadCompletedParcel(Parcel* parcel) {
    if (parcel == nullptr) {
        return;
    }
    parcel->status = "Delivered";
    completedHistory.pushBack(parcel);
}

// Task ID: RW-204 & RW-202

Parcel* DeliveryManager::dispatchNextUrgent() {
    if (urgentHeap.isEmpty()) {
        return nullptr;
    }
    UrgentRequest req;
    urgentHeap.pop(req);
    Parcel* parcel = req.parcel;
    if (parcel == nullptr) {
        return nullptr;
    }

    string prevStatus = parcel->status;
    parcel->status = "Delivered";
    completedHistory.pushBack(parcel);

    undoStack.push(UndoRecord(
        UNDO_DISPATCH_URGENT,
        parcel,
        prevStatus,
        parcel->status,
        "Dispatched urgent parcel #" + to_string(parcel->parcelId)
    ));
    return parcel;
}

// Task ID: RW-201 & RW-202
Parcel* DeliveryManager::dispatchNextNormal() {
    if (normalQueue.isEmpty()) {
        return nullptr;
    }
    Parcel* parcel = nullptr;
    normalQueue.dequeue(parcel);
    if (parcel == nullptr) {
        return nullptr;
    }

    string prevStatus = parcel->status;
    parcel->status = "Delivered";
    completedHistory.pushBack(parcel);

    undoStack.push(UndoRecord(
        UNDO_DISPATCH_NORMAL,
        parcel,
        prevStatus,
        parcel->status,
        "Dispatched normal parcel #" + to_string(parcel->parcelId)
    ));
    return parcel;
}

// Task ID: RW-203
bool DeliveryManager::undoLastAction(string& summaryOut) {
    if (undoStack.isEmpty()) {
        summaryOut = "Nothing to undo (Undo stack is empty).";
        return false;
    }

    UndoRecord rec;
    undoStack.pop(rec);

    if (rec.parcel == nullptr) {
        summaryOut = "Skipped invalid undo record.";
        return false;
    }

    if (rec.actionType == UNDO_SCHEDULE_NORMAL) {
        removeParcelFromNormalQueue(rec.parcel);
        rec.parcel->status = rec.previousStatus;
        summaryOut = "Undid: " + rec.description + " (status restored to '" + rec.previousStatus + "').";
        return true;
    }

    if (rec.actionType == UNDO_SCHEDULE_URGENT) {
        removeParcelFromUrgentHeap(rec.parcel);
        rec.parcel->status = rec.previousStatus;
        summaryOut = "Undid: " + rec.description + " (status restored to '" + rec.previousStatus + "').";
        return true;
    }

    if (rec.actionType == UNDO_DISPATCH_NORMAL) {
        if (!completedHistory.isEmpty() && completedHistory.getBack() == rec.parcel) {
            completedHistory.popBack();
        }
        else {
            completedHistory.removeFirstMatch(rec.parcel);
        }
        rec.parcel->status = rec.previousStatus;
        prependToNormalQueue(rec.parcel);
        summaryOut = "Undid: " + rec.description + " (parcel returned to front of Normal Queue).";
        return true;
    }

    if (rec.actionType == UNDO_DISPATCH_URGENT) {
        if (!completedHistory.isEmpty() && completedHistory.getBack() == rec.parcel) {
            completedHistory.popBack();
        }
        else {
            completedHistory.removeFirstMatch(rec.parcel);
        }
        rec.parcel->status = rec.previousStatus;
        urgentHeap.push(UrgentRequest(rec.parcel, rec.parcel->priority, rec.parcel->arrivalSequence));
        summaryOut = "Undid: " + rec.description + " (parcel restored to Urgent Priority Heap).";
        return true;
    }

    summaryOut = "Unknown undo action type.";
    return false;
}

void DeliveryManager::displayPendingNormal() const {
    cout << "\n  --- Normal Delivery Queue (FIFO) [" << normalQueue.size() << "] ---" << endl;
    if (normalQueue.isEmpty()) {
        cout << "  (No normal parcels pending)" << endl;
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

    Queue<Parcel*> copyQueue = normalQueue;
    while (!copyQueue.isEmpty()) {
        Parcel* p = nullptr;
        copyQueue.dequeue(p);
        if (p != nullptr) {
            cout << "  ";
            p->displaySummaryRow();
        }
    }
}

void DeliveryManager::displayPendingUrgent() const {
    cout << "\n  --- Urgent Delivery Heap (Priority Order) [" << urgentHeap.size() << "] ---" << endl;
    if (urgentHeap.isEmpty()) {
        cout << "  (No urgent parcels pending)" << endl;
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

    PriorityHeap<UrgentRequest> copyHeap = urgentHeap;
    while (!copyHeap.isEmpty()) {
        UrgentRequest req;
        copyHeap.pop(req);
        if (req.parcel != nullptr) {
            cout << "  ";
            req.parcel->displaySummaryRow();
        }
    }
}

void DeliveryManager::displayCompletedHistory() const {
    cout << "\n  --- Completed Delivery History (Linked List) [" << completedHistory.size() << "] ---" << endl;
    if (completedHistory.isEmpty()) {
        cout << "  (No completed deliveries recorded yet)" << endl;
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

    LinkedList<Parcel*>::Node* cur = completedHistory.getHead();
    while (cur != nullptr) {
        if (cur->data != nullptr) {
            cout << "  ";
            cur->data->displaySummaryRow();
        }
        cur = cur->next;
    }
}

void DeliveryManager::displayUndoHistory() const {
    cout << "\n  --- Undo Stack Summary [" << undoStack.size() << " action(s) reversible] ---" << endl;
    if (undoStack.isEmpty()) {
        cout << "  (Undo stack is empty)" << endl;
        return;
    }
    Stack<UndoRecord> copyStack = undoStack;
    int idx = 1;
    while (!copyStack.isEmpty()) {
        UndoRecord rec;
        copyStack.pop(rec);
        cout << "  " << idx++ << ". " << rec.description << endl;
    }
}

int DeliveryManager::getNormalQueueCount() const {
    return normalQueue.size();
}

int DeliveryManager::getUrgentHeapCount() const {
    return urgentHeap.size();
}

int DeliveryManager::getCompletedCount() const {
    return completedHistory.size();
}

int DeliveryManager::getUndoStackCount() const {
    return undoStack.size();
}

void DeliveryManager::clear() {
    normalQueue.clear();
    urgentHeap.clear();
    completedHistory.clear();
    undoStack.clear();
}
