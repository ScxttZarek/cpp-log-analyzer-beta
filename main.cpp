#include <algorithm>
#include <cctype>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

struct Counts { std::uint64_t info = 0, warn = 0, error = 0, other = 0; };

Counts analyze(std::istream& in) {
    Counts result;
    std::string line;
    while (std::getline(in, line)) {
        std::istringstream words(line);
        std::string level;
        words >> level;
        if (level.size() >= 2 && level.front() == '[' && level.back() == ']')
            level = level.substr(1, level.size() - 2);
        std::transform(level.begin(), level.end(), level.begin(),
                       [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
        if (level == "INFO") ++result.info;
        else if (level == "WARN" || level == "WARNING") ++result.warn;
        else if (level == "ERROR") ++result.error;
        else ++result.other;
    }
    return result;
}
int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Uso: log-analyzer <arquivo> | --self-test\n";
        return 2;
    }
    if (std::string(argv[1]) == "--self-test") {
        std::istringstream input("INFO pronto\n[warn] aviso\nWARNING outro\n[ERROR] falhou\ntexto\n\n");
        auto c = analyze(input);
        if (c.info != 1 || c.warn != 2 || c.error != 1 || c.other != 2) return 1;
        std::istringstream empty("");
        auto e = analyze(empty);
        if (e.info || e.warn || e.error || e.other) return 1;
        std::cout << "Testes OK\n";
        return 0;
    }
    std::ifstream input(argv[1]);
    if (!input) {
        std::cerr << "Não foi possível abrir o arquivo.\n";
        return 1;
    }
    auto c = analyze(input);
    if (input.bad()) { std::cerr << "Erro de leitura.\n"; return 1; }
    std::cout << "INFO: " << c.info << "\nWARN: " << c.warn
              << "\nERROR: " << c.error << "\nOUTROS: " << c.other << '\n';
}
