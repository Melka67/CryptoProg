#include <iostream>
#include <fstream>
#include <string>
#include <crypto++/sha.h>
#include <crypto++/hex.h>
#include <crypto++/files.h>

using namespace std;
using namespace CryptoPP;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cerr << "Использование: " << argv[0] << " <имя файла>" << endl;
        return 1;
    }

    string filename = argv[1];
    string digest;

    try {
        SHA256 hash;
        FileSource file(filename.c_str(), true, 
                        new HashFilter(hash, 
                                      new HexEncoder(
                                      new StringSink(digest))));
    } catch(const Exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
        return 1;
    }

    cout << "SHA-256 хэш файла '" << filename << "':" << endl;
    cout << digest << endl;

    return 0;
}