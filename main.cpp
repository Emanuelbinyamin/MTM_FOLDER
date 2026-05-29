#include <iostream>
#include <string>
#include "BlockChain.h"
#include "Utilities.h"

int main(int argc, char **argv) {
    if (argc != 4) {
        std::cout << getErrorMessage() << std::endl;
        return 1;
    }
    string operation = argv[1], source = argv[2], target = argv[3];
    ifstream sourceInputFile(source);
    BlockChain blockChain = BlockChainLoad(sourceInputFile);
    if (operation == "format") {
        ofstream targetOutputFile(target);
        BlockChainDump(blockChain, targetOutputFile);
    } else if (operation == "hash") {
        ofstream targetOutputFile(target);
        BlockChainDumpHashed(blockChain, targetOutputFile);
    } else if (operation == "compress") {
        ofstream targetOutputFile(target);
        BlockChainCompress(blockChain);
        BlockChainDump(blockChain, targetOutputFile);
    } else if (operation == "verify") {
        ifstream targetInputFile(target);
        if (BlockChainVerifyFile(blockChain, targetInputFile)) {
            std::cout << "Verification passed" << std::endl;
        } else {
            std::cout << "Verification failed" << std::endl;
        }
    } else {
        BlockChainDestroy(blockChain);
        std::cout << getErrorMessage() << std::endl;
        return 1;
    }
    BlockChainDestroy(blockChain);
    return 0;
}
