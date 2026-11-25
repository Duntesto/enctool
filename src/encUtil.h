#include <string>
#include <filesystem>

using namespace std;

unsigned char encryptByte(unsigned char, unsigned char);
unsigned char decryptByte(unsigned char, unsigned char);
unsigned char transformByte(unsigned char, unsigned char, bool);
void changeSameFileContent(string, string, bool, streamsize);
void changeDifferentFileContent(string, string, string, bool, streamsize);