#include <iostream>
#include <fstream>
#include <string>
#include <cryptopp/sha.h>
#include <cryptopp/files.h>
#include <cryptopp/hex.h>

using namespace std;
using namespace CryptoPP;

int main(int argc, char* argv[]) {
    // Проверяем, что пользователь передал имя файла
    if (argc != 2) {
        cerr << "Usage: " << argv[0] << " <filename>" << endl;
        return 1;
    }

    string filename = argv[1];
    string result;

    try {
        // Инициализируем алгоритм SHA-256
        SHA256 hash;
        // Читаем файл и передаем данные в хеш-функцию, результат переводим в HEX и пишем в строку
        FileSource fs(filename.c_str(), true, new HashFilter(hash, new HexEncoder(new StringSink(result))));
        
        cout << "SHA-256: " << result << endl;
    } catch (const Exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}