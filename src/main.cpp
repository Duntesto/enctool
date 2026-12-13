#include <string>
#include "CLI11.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include "encUtil.h"

using namespace std;

streamsize chunkSize = 64 * 1024;

#ifndef VERSION
#define VERSION 1.0
#endif

/**
 * Checks if the file exists and is not a directory
 */
bool checkFileExistsNoDirectory(string);


/**
 * Makes custom formatting for the CLI11 help output
 */
class MultiUsageFormatter : public CLI::Formatter
{
public:
    /**
     * Overrides the usage text displayed to the user when passing --help flag
     */
    string make_usage(const CLI::App *app, string name) const override
    {
        string usage_label = get_label("Usage");

        string usage_str = usage_label + ": " + name + " [options] (-k|-p|--key|--password) <key> ((-e|--enc|--encrypt)|(-d|--dec|--decrypt)) <file>\n";

        string padding(usage_label.size() + 2, ' ');
        usage_str += padding + name + " [options] (-k|-p|--key|--password) <key> ((-e|--enc|--encrypt)|(-d|--dec|--decrypt)) -i <file>";

        return usage_str;
    }
};

int main(int argc, char *argv[])
{
    // initializes the application
    CLI::App app{"An encryption tool designed by group 2 for the Operating System course's presentation.", "enctool"};
    app.set_version_flag("--version", "EncTool version " + to_string(VERSION));

    // place the custom formatter
    app.formatter(make_shared<MultiUsageFormatter>());

    // initializes the flags and fields needed
    string inputFilepath = "", outputFilepath = "", key = "";
    bool verbose_flag = false, encrypt_flag = false, decrypt_flag = false;

    // create mutually exclusive flags. when passing flag -e sets the encryption flag to true, when passing the -d flag sets the decryption flag to true
    auto *encryption_group = app.add_option_group("Encryption group");
    encryption_group->add_flag("-e,--enc,--encrypt", encrypt_flag, "Encrypt the input file and put the result in output file");
    encryption_group->add_flag("-d,--dec,--decrypt", decrypt_flag, "Decrypt the input file and put the result in output file");

    // Adds the rest of the options
    app.add_option("file,-i,--in,--inputfile", inputFilepath, "Path of file to encrypt or decrypt")
        ->required()
        ->type_name("PATH");
    app.add_option("-o,--out,--outfile", outputFilepath, "Path of file to override with the encryption/decryption result. Defaults to the input file")
        ->type_name("PATH");
    app.add_option("-k,-p,--key,--password", key, "The key/password that will encrypt/decrypt the file")
        ->required()
        ->type_name("STR");
    app.add_flag("-v,--verbose", verbose_flag, "Show when each operation executes");

    std::map<std::string, int> bufferSizeUnits{{"byte", 1}, {"KB", 1000}, {"MB", 1000000}, {"KiB", 1024}, {"MiB", 1048576}};

    app.add_option("-c,--chunk-size", chunkSize, "Set the chunk size to be encrypted/decrypted at once. Defaults to 64 KibiByte")
        ->transform(CLI::AsNumberWithUnit(bufferSizeUnits))
        ->check(CLI::Range(1, 1024 * 1024)) // minimum of 1 byte, maximum of 1 MiB
        ->type_name("Byte")
        ->capture_default_str();

    // ensures that only a single option can be passed from the encryption group
    encryption_group->require_option(1);

    // process and handles the arguments passed from the user.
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
        // executes when only one file is passed. It overrides the file passed with the encrypted/decrypted content of the same file
        if (outputFilepath.empty())
        {
#ifdef DEBUG
            cout << "outputFilepath not given, write on the same file" << 2 << endl;
#endif
            if(verbose_flag)
                cout << (encrypt_flag? "Encrypting" : "Decrypting") << " content of input file \"" << inputFilepath << '\"' << endl;
            changeSameFileContent(inputFilepath, key, encrypt_flag, chunkSize);
#ifdef DEBUG
            cout << "finished writing on same file" << 3 << endl;
#endif
        }
        // will execute when two files are passed. Will only override the output file with the encrypted/decrypted contents of the input file
        else
        {
#ifdef DEBUG
            cout << "outputFilepath given, writing on the output file" << 4 << endl;
#endif
            if(verbose_flag)
                cout << (encrypt_flag? "Encrypting" : "Decrypting") << " content of input file \"" << inputFilepath 
                << "\" and put result in output file " << outputFilepath << endl;
            changeDifferentFileContent(inputFilepath, outputFilepath, key, encrypt_flag, chunkSize);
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