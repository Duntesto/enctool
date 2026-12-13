#include <string>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
#include <stdexcept>
#include "encUtil.h"

using namespace std;

uint8_t encryptByte(uint8_t og, uint8_t keyChar)
{
    uint8_t x = (uint8_t)(og + keyChar); // add, wraps mod 256
    return (uint8_t)((x << 3) | (x >> 5)); // rotate left 3
}

uint8_t decryptByte(uint8_t cipher, uint8_t keyChar)
{
    
    uint8_t x = (uint8_t)((cipher >> 3) | (cipher << 5)); // rotate right 3
    return (uint8_t)(x - keyChar); // subtract, wraps mod 256
}

uint8_t transformByte(uint8_t og, uint8_t keyChar, bool enc)
{
    return enc ? encryptByte(og, keyChar) : decryptByte(og, keyChar);
}

void changeSameFileContent(string path, string key, bool type, streamsize chunkSize)
{
#ifdef DEBUG
    cout << "running changeSameFileContent " << 9 << endl;
#endif

    // starts a file stream in binary mode enabling both read and write
    fstream f(path, ios::in | ios::out | ios::binary);
    if (!f)
    {
        throw runtime_error("Could not open file");
    }
#ifdef DEBUG
    cout << "Running changeSameFileContent opened with \"" << path << "\" " << 10 << endl;
#endif

    // creates the buffer that will hold the content of the file
    vector<char> buf(chunkSize);

    streampos pos = 0;
    streampos keyPos = 0;

#ifdef DEBUG
    cout << "entering loop in changeSameFileContent " << 17 << endl;
#endif
    // will run until all the bytes of the file (excluding the EOF byte) have been transformed
    while (true)
    {
        // will read the content of the file equals to the size of the buffer starting at pos
        f.seekg(pos);
        f.read(buf.data(), buf.size());

        // from the actual amount of the bytes loaded, if no bytes were loaded then we exit the loop
        streamsize n = f.gcount();
#ifdef DEBUG
        cout << "in loop, val of n is " << n << " " << 18 << endl;
#endif
        if (n <= 0)
            break;

        // will transform each byte in the buffer
        for (streamsize i = 0; i < n; ++i)
        {
#ifdef DEBUG
            cout << "\t-Byte before change: " << buf[i] << " with i equal " << i << " " << 19 << endl;
#endif
            buf[i] = transformByte(buf[i], key.at(keyPos), type);
#ifdef DEBUG
            cout << "\t-Byte after change: " << buf[i] << " with i equal " << i << " " << 15 << endl;
            cout << "\t-Current keyPos " << keyPos << " with key equal " << key.at(keyPos) << " " << 16 << "\n"
                      << endl;
#endif
            keyPos += 1ll;
            keyPos = keyPos % key.length();
        }

        f.clear();
        f.seekp(pos);
        f.write(buf.data(), n);
        f.flush();

        pos += n;
    }
}
void changeDifferentFileContent(string inPath, string outPath, string key, bool type, streamsize chunkSize)
{
#ifdef DEBUG
    cout << "Running changeDifferentFileContent with opened \"" << inPath << "\" and \"" << outPath << "\" " << 11 << endl;
#endif
    ifstream inFile(inPath, ios::binary);
    if (!inFile)
    {
        throw runtime_error("Could not open file for read");
    }
    ofstream outFile(outPath, ios::binary);
    if (!outFile)
    {
        throw runtime_error("Could not open file for read");
    }

    vector<char> buf(chunkSize);
    streampos keyPos = 0;
#ifdef DEBUG
    cout << "entering loop in changeDifferentFileContent " << 12 << endl;
#endif
    while (true)
    {

        inFile.read(buf.data(), buf.size());
        streamsize n = inFile.gcount();
#ifdef DEBUG
        cout << "in loop, val of n is " << n << " " << 13 << endl;
#endif
        if (n <= 0)
            break;

        for (streamsize i = 0; i < n; ++i)
        {
#ifdef DEBUG
            cout << "\t-Byte before change: " << buf[i] << " with i equal " << i << " " << 14 << endl;
#endif
            buf[i] = transformByte(buf[i], key.at(keyPos), type);
#ifdef DEBUG
            cout << "\t-Byte after change: " << buf[i] << " with n equal " << i << " " << 15 << endl;
            cout << "\t-Current keyPos " << keyPos << " with key equal " << key.at(keyPos) << " " << 16 << "\n"
                      << endl;
#endif

            keyPos += 1ll;
            keyPos = keyPos % key.length();
        }

        inFile.clear();
        outFile.write(buf.data(), n);
        outFile.flush();
    }
}