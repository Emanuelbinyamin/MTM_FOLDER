#include "BlockChain.h"

Block* BlockInit(Transaction* transaction, const string &time) {
    Block* block = new Block;
    block->transaction = transaction;
    block->timestamp = time;
    block->next = nullptr;
    return block;
}

BlockChain BlockChainInit() {
    BlockChain emptyBlockChain = {};
    emptyBlockChain.head = nullptr;
    return emptyBlockChain;
}

void BlockChainDestroy(BlockChain &blockChain) {
    while (blockChain.head != nullptr) {
        Block* current = blockChain.head;
        delete current->transaction;
        blockChain.head = current->next;
        delete current;
    }
}

int BlockChainGetSize(const BlockChain &blockChain) {
    int size = 0;
    Block *curr = blockChain.head;
    while (curr != nullptr) {
        curr = curr->next;
        size++;
    }
    return size;
}

int BlockChainPersonalBalance(const BlockChain &blockChain, const string &name) {
    int balance = 0;
    Block *curr = blockChain.head;
    while (curr != nullptr) {
        Transaction *currTransaction = curr->transaction;
        if (currTransaction != nullptr) {
            if (currTransaction->sender == name) {
                balance -= currTransaction->value;
            }
            if (currTransaction->receiver == name) {
                balance += currTransaction->value;
            }
        }
        curr = curr->next;
    }
    return balance;
}

void BlockChainAppendTransaction(
    BlockChain &blockChain,
    unsigned int value,
    const string &sender,
    const string &receiver,
    const string &timestamp
) {
    Transaction *transaction = new Transaction();
    transaction->receiver = receiver;
    transaction->sender = sender;
    transaction->value = value;
    Block *head = BlockInit(transaction, timestamp);
    head->next = blockChain.head;
    blockChain.head = head;
}

void BlockChainAppendTransaction(
    BlockChain &blockChain,
    const Transaction &transaction,
    const string &timestamp
) {
    BlockChainAppendTransaction(blockChain,transaction.value,
        transaction.sender, transaction.receiver, timestamp);
}

// BlockChain BlockChainLoad(ifstream &file) {
//     unsigned int value;
//     string sender, receiver, timestamp;
//     while (file >> sender >> receiver >> value >> timestamp) {
//
//     }
// }