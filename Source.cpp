#include <iostream>
#include <fstream>

class FileViewer {
public:
    virtual void Display(const char* path) {
        std::ifstream file;
        file.open(path);

        if (!file.is_open()) {
            std::cout << "error: could not open file" << std::endl;
            return;
        }

        char ch;
        while (file.get(ch)) {
            ProcessChar(ch);
        }

        file.close();
        std::cout << std::endl;
    }

protected:
    virtual void ProcessChar(char ch) {
        std::cout << ch;
    }
};

class AsciiViewer : public FileViewer {
protected:
    void ProcessChar(char ch) {
        std::cout << (int)(unsigned char)ch << " ";
    }
};

class BinaryViewer : public FileViewer {
protected:
    void ProcessChar(char ch) {
        for (int i = 7; i >= 0; i--) {
            std::cout << ((ch >> i) & 1);
        }
        std::cout << " ";
    }
};

int main() {
    const char* filename = "test.txt";

    std::ofstream out;
    out.open(filename);
    out << "abc";
    out.close();

    FileViewer base;
    AsciiViewer ascii;
    BinaryViewer bin;

    std::cout << "plain text:" << std::endl;
    base.Display(filename);

    std::cout << "ascii codes:" << std::endl;
    ascii.Display(filename);

    std::cout << "binary view:" << std::endl;
    bin.Display(filename);
}