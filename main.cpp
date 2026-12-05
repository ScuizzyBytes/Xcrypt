#include <iostream>
#include <fstream>
#include <cstdint>
#include <string>
#include <vector>

using namespace std;

void xcrypt_buffer(vector<uint8_t>& data, const string& code) {
    if (code.empty()) return;

    for (size_t i = 0; i < data.size(); ++i) {
        data[i] ^= static_cast<uint8_t>(code[i % code.size()]);
    }
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "Russian");

    if (argc != 4) {
        cerr << "You need to put 4 arguments!\n";
        return 1;
    }

    const string input_path = argv[1];
    const string output_path = argv[2];
    const string key = argv[3];

    ifstream in(input_path, ios::binary | ios::ate);
    if (!in) {
        cerr << "Failed to open file!";
        return 1;
    }
    
    const auto file_size = in.tellg();
    in.seekg(0, ios::beg);

    vector<uint8_t> data(static_cast<size_t>(file_size));
    if (file_size > 0 && !in.read(reinterpret_cast<char*>(data.data()), file_size)) {
        cerr << "Failed reading file!";
        return 1;
    }

    xcrypt_buffer(data, key);

    ofstream out(output_path, ios::binary);
    if (!out) {
        cerr << "Failed to open file!";
        return 1;
    }

    if (!data.empty() && !out.write(reinterpret_cast<const char*>(data.data()), static_cast<streamsize>(data.size()))) {
        cerr << "Failed to write file!";
        return 1;
    }
    
    return 0;

}