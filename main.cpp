#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cctype>
#include "cal.hpp"

bool nonSpc(const std::string& s) {
    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (!std::isspace(c)) return true;
    }
    return false;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "use: " << argv[0] << " <file>\n";
        return 1;
    }

    std::ifstream in(argv[1]);
    if (!in) {
        std::cerr << "err: cant open " << argv[1] << "\n";
        return 1;
    }

    std::string line;
    int ln = 0;

    while (std::getline(in, line)) {
        ++ln;
        if (!nonSpc(line)) continue;

        std::istringstream ss(line);
        std::string a, b;
        if (!(ss >> a >> b)) {
            std::cout << "line " << ln << ": bad format\n";
            continue;
        }

        bool va = chkDbl(a);
        bool vb = chkDbl(b);

        if (!va || !vb) {
            if (!va && !vb) std::cout << "line " << ln << ": bad " << a << " and " << b << "\n";
            else if (!va) std::cout << "line " << ln << ": bad " << a << "\n";
            else std::cout << "line " << ln << ": bad " << b << "\n";
            continue;
        }

        std::string sum = addDbl(a, b);
        std::cout << "line " << ln << ": " << a << " + " << b << " = " << sum << "\n";
    }

    return 0;
}
