#include <iostream>
#include <fstream>
#include <string>
#include <crypto++/aes.h>
#include <crypto++/modes.h>
#include <crypto++/filters.h>
#include <crypto++/hex.h>
#include <crypto++/pwdbased.h>
#include <crypto++/osrng.h>
#include <crypto++/files.h>

using namespace std;
using namespace CryptoPP;

void DeriveKey(const string& password, CryptoPP::byte* key, size_t keySize, CryptoPP::byte* iv, size_t ivSize) {
    PKCS12_PBKDF<SHA256> pbkdf;
    CryptoPP::byte salt[] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
    
    pbkdf.DeriveKey(key, keySize, 0, (CryptoPP::byte*)password.data(), password.size(), 
                    salt, sizeof(salt), 1024, 0.0);
    
    AutoSeededRandomPool prng;
    prng.GenerateBlock(iv, ivSize);
}

void EncryptFile(const string& inputFile, const string& outputFile, const string& password) {
    try {
        CryptoPP::byte key[AES::DEFAULT_KEYLENGTH];
        CryptoPP::byte iv[AES::BLOCKSIZE];
        
        DeriveKey(password, key, sizeof(key), iv, sizeof(iv));
        
        CBC_Mode<AES>::Encryption encryption;
        encryption.SetKeyWithIV(key, sizeof(key), iv, sizeof(iv));
        
        ifstream in(inputFile, ios::binary);
        ofstream out(outputFile, ios::binary);
        
        out.write(reinterpret_cast<char*>(iv), sizeof(iv));
        
        FileSource fileSource(in, true, 
                            new StreamTransformationFilter(encryption, 
                                                          new FileSink(out)));
        
        cout << "Файл зашифрован: " << outputFile << endl;
    } catch(const Exception& e) {
        cerr << "Ошибка шифрования: " << e.what() << endl;
    }
}

void DecryptFile(const string& inputFile, const string& outputFile, const string& password) {
    try {
        CryptoPP::byte key[AES::DEFAULT_KEYLENGTH];
        CryptoPP::byte iv[AES::BLOCKSIZE];
        
        DeriveKey(password, key, sizeof(key), iv, 0);
        
        ifstream in(inputFile, ios::binary);
        
        in.read(reinterpret_cast<char*>(iv), sizeof(iv));
        
        CBC_Mode<AES>::Decryption decryption;
        decryption.SetKeyWithIV(key, sizeof(key), iv, sizeof(iv));
        
        ofstream out(outputFile, ios::binary);
        
        FileSource fileSource(in, true, 
                            new StreamTransformationFilter(decryption, 
                                                          new FileSink(out)));
        
        cout << "Файл расшифрован: " << outputFile << endl;
    } catch(const Exception& e) {
        cerr << "Ошибка расшифрования: " << e.what() << endl;
    }
}

int main(int argc, char* argv[]) {
    if (argc != 5) {
        cerr << "Использование: " << argv[0] << " <encrypt|decrypt> <входной файл> <выходной файл> <пароль>" << endl;
        return 1;
    }
    
    string mode = argv[1];
    string inputFile = argv[2];
    string outputFile = argv[3];
    string password = argv[4];
    
    if (mode == "encrypt") {
        EncryptFile(inputFile, outputFile, password);
    } else if (mode == "decrypt") {
        DecryptFile(inputFile, outputFile, password);
    } else {
        cerr << "Неверный режим. Используйте 'encrypt' или 'decrypt'" << endl;
        return 1;
    }
    
    return 0;
}