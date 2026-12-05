#include <iostream>
#include <fstream>
#include <string>

// --- Необходимые заголовки Crypto++ ---
#include <cryptopp/aes.h>
#include <cryptopp/modes.h>
#include <cryptopp/filters.h> // Для StreamTransformationFilter и HashFilter
#include <cryptopp/files.h>   // Для FileSource и FileSink (исправляет 2-ю ошибку)
#include <cryptopp/osrng.h>
#include <cryptopp/sha.h>
#include <cryptopp/hex.h>

using namespace std;
using namespace CryptoPP;

// Функция превращает строковый пароль в 32-байтовый ключ (AES-256)
SecByteBlock getKey(const string& password) {
    SecByteBlock key(AES::MAX_KEYLENGTH);
    SHA256 hash;
    // Используем (const unsigned char*) вместо (const byte*), чтобы избежать ошибки компиляции
    hash.CalculateDigest(key, (const unsigned char*)password.data(), password.size());
    return key;
}

void encryptFile(const string& inFile, const string& outFile, const string& password) {
    SecByteBlock key = getKey(password);
    
    // Генерируем случайный IV (вектор инициализации) размером 16 байт
    AutoSeededRandomPool prng;
    SecByteBlock iv(AES::BLOCKSIZE);
    prng.GenerateBlock(iv, iv.size());

    try {
        ifstream fin(inFile, ios::binary);
        ofstream fout(outFile, ios::binary);
        if (!fin) throw runtime_error("Input file not found");

        // Записываем IV в самое начало выходного файла
        fout.write((char*)iv.BytePtr(), iv.size());

        // Настраиваем шифр AES в режиме CBC
        CBC_Mode<AES>::Encryption e;
        e.SetKeyWithIV(key, key.size(), iv);

        // Шифруем данные из файла и пишем в другой файл
        FileSource fs(fin, true, new StreamTransformationFilter(e, new FileSink(fout)));
        cout << "Encrypted successfully -> " << outFile << endl;
    } catch (const Exception& e) {
        cerr << "Error: " << e.what() << endl;
    }
}

void decryptFile(const string& inFile, const string& outFile, const string& password) {
    SecByteBlock key = getKey(password);

    try {
        ifstream fin(inFile, ios::binary);
        ofstream fout(outFile, ios::binary);
        if (!fin) throw runtime_error("Encrypted file not found");

        // Читаем первые 16 байт (наш IV) из зашифрованного файла
        SecByteBlock iv(AES::BLOCKSIZE);
        fin.read((char*)iv.BytePtr(), iv.size());

        CBC_Mode<AES>::Decryption d;
        d.SetKeyWithIV(key, key.size(), iv);

        // Расшифровываем и пишем в файл
        FileSource fs(fin, true, new StreamTransformationFilter(d, new FileSink(fout)));
        cout << "Decrypted successfully -> " << outFile << endl;
    } catch (const Exception& e) {
        cerr << "Error (wrong password?): " << e.what() << endl;
    }
}

int main() {
    int choice;
    string inFile, outFile, password;

    cout << "--- Программа шифрования AES-CBC ---\n";
    cout << "1. Зашифровать файл\n";
    cout << "2. Расшифровать файл\n";
    cout << "Выберите режим (1 или 2): ";
    cin >> choice;

    cout << "Введите имя входного файла: ";
    cin >> inFile;
    cout << "Введите имя выходного файла: ";
    cin >> outFile;
    cout << "Введите пароль (ключ): ";
    cin >> password;

    if (choice == 1) {
        encryptFile(inFile, outFile, password);
    } else if (choice == 2) {
        decryptFile(inFile, outFile, password);
    } else {
        cout << "Неверный выбор!" << endl;
    }

    return 0;
}