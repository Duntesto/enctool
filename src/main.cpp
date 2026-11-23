#include <string>
#include "CLI11.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
#include <stdexcept>

using namespace std;

streamsize chunkSize = 64 * 1024;

#ifndef VERSION
#define VERSION 1.0
#endif

bool checkFileExistsNoDirectory(string);
unsigned char decryptByte(unsigned char, unsigned char);
unsigned char encryptByte(unsigned char, unsigned char);
unsigned char transformByte(unsigned char, unsigned char, bool);
void changeSameFileContent(string, string, bool);
void changeDifferentFileContent(string, string, string, bool);

class MultiUsageFormatter : public CLI::Formatter
{
public:
    string make_usage(const CLI::App *app, string name) const override
    {
        string usage_label = get_label("Usage");

        string usage_str = usage_label + ": " + name + " [options] (-e|-t|-d) <file>\n";

        string padding(usage_label.size() + 2, ' ');
        usage_str += padding + name + " [options] (-e|-t|-d) -i <file>";

        return usage_str;
    }
};

int main(int argc, char *argv[])
{
    CLI::App app{"An encryption tool designed by M.M.A. for the Operating System course's presentation.", "enctool"};
    app.set_version_flag("--version", "EncTool version " + to_string(VERSION));

    app.formatter(make_shared<MultiUsageFormatter>());

    string inputFilepath = "", outputFilepath = "", key = "";
    bool verbose_flag = false, encrypt_flag = true, decrypt_flag = false;

    auto *encryption_group = app.add_option_group("Encryption group");
    encryption_group->add_flag("-e,--enc,--encrypt", encrypt_flag, "Encrypt the input file and put the result in output file");
    encryption_group->add_flag("-d,--dec,--decrypt", decrypt_flag, "Decrypt the input file and put the result in output file");

    app.add_option("file,-i,--in,--inputfile", inputFilepath, "Path of file to encrypt or decrypt")
        ->required()
        ->type_name("PATH");
    app.add_option("-o,--out,--outfile", outputFilepath, "Path of file to override with the encryption/decryption result. Defaults to the input file")
        ->type_name("PATH");
    app.add_option("-k,-p,--key,--password", key, "The key/password that will encrypt/decrypt the file")
        ->type_name("STR");
    app.add_flag("-v,--verbose", verbose_flag, "Show when each operation executes");
    app.add_option("-c,--chunk-size", chunkSize, "Set the chunk size to be encrypted/decrypted at once. Defaults to 64 KibiByte")
        ->type_name("INT");

    encryption_group->require_option(1);

    CLI11_PARSE(app, argc, argv);

#ifdef DEBUG
    cout
        << "outputFilepath: " << outputFilepath
        << "\ninputFilepath: " << inputFilepath
        << "\nkey: " << key
        << "\nverbose_flag: " << verbose_flag
        << "\nchunkSize: " << chunkSize
        << "\nencrypt_flag: " << encrypt_flag
        << "\ndecrypt_flag: " << decrypt_flag
        << endl;
#endif

    if (!checkFileExistsNoDirectory(inputFilepath))
    {
        cerr << "Input file \"" << inputFilepath << "\" is not a file or is a directory";
        return 1;
    }
#ifdef DEBUG
    cout << "input File exists and correct format" << 1 << endl;
#endif

    try
    {
        if (outputFilepath.empty())
        {
#ifdef DEBUG
            cout << "outputFilepath not given, write on the same file" << 2 << endl;
#endif
            if(verbose_flag)
                cout << (encrypt_flag? "Encrypting" : "Decrypting") << " content of input file \"" << inputFilepath << '\"' << endl;
            changeSameFileContent(inputFilepath, key, encrypt_flag);
#ifdef DEBUG
            cout << "finished writing on same file" << 3 << endl;
#endif
        }
        else
        {
#ifdef DEBUG
            cout << "outputFilepath given, writing on the output file" << 4 << endl;
#endif
            if(verbose_flag)
                cout << (encrypt_flag? "Encrypting" : "Decrypting") << " content of input file \"" << inputFilepath 
                << "\" and put result in output file " << outputFilepath << endl;
            changeDifferentFileContent(inputFilepath, outputFilepath, key, encrypt_flag);
#ifdef DEBUG
            cout << "Finished writing to output file" << 5 << endl;
#endif
        }
    }
    catch (runtime_error &e)
    {
        cerr << "Error with file: " << e.what() << '\n';
        return EXIT_FAILURE;
    }

    if(verbose_flag)
                cout << "Finished " << (encrypt_flag? "Encrypting" : "Decrypting") << " file" << endl;

    return 0;
}

bool checkFileExistsNoDirectory(string filepath)
{
#ifdef DEBUG
    cout << "running checkFileExistsNoDirectory with " << filepath << 6 << endl;
#endif
    if (filesystem::exists(filepath) && filesystem::is_regular_file(filepath))
    {
#ifdef DEBUG
        cout << "checkFileExistsNoDirectory returned true" << 7 << endl;
#endif
        return true;
    }
    else
    {
#ifdef DEBUG
        cout << "ran returned false" << 8 << endl;
#endif
        return false;
    }
}

unsigned char encryptByte(unsigned char og, unsigned char keyChar)
{
    // character xor character of key
    return og ^ keyChar;
}

unsigned char decryptByte(unsigned char og, unsigned char keyChar)
{
    return encryptByte(og, keyChar);
}

unsigned char transformByte(unsigned char og, unsigned char keyChar, bool enc)
{
    return enc ? encryptByte(og, keyChar) : decryptByte(og, keyChar);
}

void changeSameFileContent(string path, string key, bool type)
{
#ifdef DEBUG
    cout << "running changeSameFileContent " << 9 << endl;
#endif

    fstream f(path, ios::in | ios::out | ios::binary);
    if (!f)
    {
        throw runtime_error("Could not open file");
    }
#ifdef DEBUG
    cout << "Running changeSameFileContent opened with \"" << path << "\" " << 10 << endl;
#endif

    vector<char> buf(chunkSize);
    streampos pos = 0;
    streampos keyPos = 0;

#ifdef DEBUG
    cout << "entering loop in changeSameFileContent " << 17 << endl;
#endif
    while (true)
    {
        f.seekg(pos);
        f.read(buf.data(), buf.size());
        streamsize n = f.gcount();
#ifdef DEBUG
        cout << "in loop, val of n is " << n << " " << 18 << endl;
#endif
        if (n <= 0)
            break;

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
void changeDifferentFileContent(string inPath, string outPath, string key, bool type)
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