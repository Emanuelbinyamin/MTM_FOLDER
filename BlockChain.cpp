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

BlockChain BlockChainLoad(ifstream &file) {
    unsigned int value;
    string sender, receiver, timestamp;
    BlockChain blockChain = BlockChainInit();
    BlockChainAppendTransaction(blockChain, 0, "", "", "");
    Block *curr = blockChain.head;
    while (file >> sender >> receiver >> value >> timestamp) {
        Transaction* transaction = new Transaction();
        transaction->value = value;
        transaction->sender = sender;
        transaction->receiver = receiver;
        Block *block = BlockInit(transaction, timestamp);
        curr->next = block;
        curr = curr->next;
    }
    Block *tempHead = blockChain.head;
    blockChain.head = blockChain.head->next;
    tempHead->next = nullptr;
    delete tempHead->transaction;
    delete tempHead;
    return blockChain;
}

void BlockChainDump(const BlockChain &blockChain, ofstream &file) {
    file << "BlockChain Info:" << std::endl;
    int count = 1;
    Block *curr = blockChain.head;
    while (curr != nullptr) {
        file << count++ << "." << std::endl;
        Transaction *currTransaction = curr->transaction;
        file << "Sender Name: " << currTransaction->sender << std::endl;
        file << "Receiver Name: " << currTransaction->receiver << std::endl;
        file << "Transaction Value: " << currTransaction->value << std::endl;
        file << "Transaction timestamp: " << curr->timestamp << std::endl;
        curr = curr->next;
    }
}

void BlockChainDumpHashed(const BlockChain &blockChain, ofstream &file) {
    Block *curr = blockChain.head;
    while (curr != nullptr) {
        Transaction *currTransaction = curr->transaction;
        if (curr->next == nullptr) {
            file << TransactionHashedMessage(*currTransaction);
        } else {
            file << TransactionHashedMessage(*currTransaction) << std::endl;
        }
        curr = curr->next;
    }
}

bool BlockChainVerifyFile(const BlockChain &blockChain, std::ifstream &file) {
    Block *curr = blockChain.head;
    string currFileHash;
    while (curr != nullptr && file >> currFileHash) {
        Transaction *currTransaction = curr->transaction;
        string currTransactionHash = TransactionHashedMessage(*currTransaction);
        if (currFileHash != currTransactionHash) {
            return false;
        }
        curr = curr->next;
    }
    if (curr != nullptr || file >> currFileHash) {
        return false;
    }
    return true;
}

void BlockChainCompress(BlockChain &blockChain) {
    Block *curr = blockChain.head;
    while (curr != nullptr && curr->next != nullptr) {
        Transaction *currTransaction = curr->transaction;
        string currSender = currTransaction->sender;
        string currReceiver = currTransaction->receiver;
        unsigned int sum = currTransaction->value;
        Block *temp = curr->next;
        Transaction *tempTransaction = temp->transaction;
        string tempSender = tempTransaction->sender;
        string tempReceiver = tempTransaction->receiver;
        if (!(currSender == tempSender && currReceiver == tempReceiver)) {
            curr = curr->next;
            continue;
        }
        while (currSender == tempSender && currReceiver == tempReceiver) {
            sum += tempTransaction->value;
            Block *deleteTemp = temp;
            temp = temp->next;
            curr->timestamp = deleteTemp->timestamp;
            deleteTemp->next = nullptr;
            delete deleteTemp->transaction;
            delete deleteTemp;
            if (temp == nullptr) {
                break;
            }
            tempTransaction = temp->transaction;
            tempSender = tempTransaction->sender;
            tempReceiver = tempTransaction->receiver;
        }
        curr->transaction->value = sum;
        curr->next = temp;
        curr = curr->next;
    }
}

void BlockChainTransform(BlockChain &blockChain, updateFunction function) {
    Block *curr = blockChain.head;
    while (curr != nullptr) {
        Transaction *currTransaction = curr->transaction;
        currTransaction->value = function(currTransaction->value);
        curr = curr->next;
    }
}