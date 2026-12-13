#include <string>
#include <filesystem>

using namespace std;

/**
 * encrypt the byte given
 * @returns encrypted byte
 * @param og the original byte/character that will be encrypted
 * @param keyChar the character that will be used for encryption
 */
unsigned char encryptByte(unsigned char, unsigned char);

/**
 * Decrypt the byte given
 * @returns the original byte before encryption
 * @param og the encrypted byte/character that will be decrypted
 * @param keyChar the character that will be used for decryption
 */
unsigned char decryptByte(unsigned char, unsigned char);

/**
 * Choose the transformation algorithm of the byte (encryption/decryption)
 * @returns the transformed byte
 * @param enc true for encryption, false for decryption
 * @param og the original byte we want to transform
 * @param keyChar processing byte will be used to transform the original byte
 */
unsigned char transformByte(unsigned char, unsigned char, bool);

/**
 * Encrypt/decrypt the contents of the same file, overriding it
 * @param path the file path
 * @param key the key that will be used for encryption/decryption
 * @param type whether to encrypt or decrypt. True for encryption, false for decryption
 * @param chunkSize the amount that will be loaded from storage at once 
 */
void changeSameFileContent(string, string, bool, streamsize);

/**
 * Encrypt/decrypt the input file and place the result into the output file, overriding the output file
 * @param inPath the path of the input file
 * @param outPath the path of the output file
 * @param key the key that will be used for encryption/decryption
 * @param type whether to encrypt or decrypt the content. True for encryption,false for decryption
 * @param chunkSize the amount of bytes that will be loaded from storage at once.
 */
void changeDifferentFileContent(string, string, string, bool, streamsize);