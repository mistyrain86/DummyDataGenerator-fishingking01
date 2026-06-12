#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <utility>

namespace JsonWriter {

// key-value pairs where the value is already JSON-encoded
using Fields = std::vector<std::pair<std::string, std::string>>;

inline std::string escape(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (unsigned char c : s) {
        if      (c == '"')  out += "\\\"";
        else if (c == '\\') out += "\\\\";
        else if (c == '\n') out += "\\n";
        else if (c == '\r') out += "\\r";
        else if (c == '\t') out += "\\t";
        else                out += static_cast<char>(c);
    }
    return out;
}

inline std::string str(const std::string& v) {
    return '"' + escape(v) + '"';
}

inline std::string num(int v) {
    return std::to_string(v);
}

inline std::string num(double v, int prec = 4) {
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(prec) << v;
    return ss.str();
}

// Writes { "arrayKey": [ ...objects... ] } to filePath
inline bool writeArrayFile(
    const std::string& filePath,
    const std::string& arrayKey,
    const std::vector<Fields>& items)
{
    std::ofstream outFile(filePath);
    if (!outFile.is_open()) return false;

    outFile << "{\n";
    outFile << "  \"" << escape(arrayKey) << "\": [\n";
    for (size_t i = 0; i < items.size(); ++i) {
        outFile << "    {\n";
        const Fields& flds = items[i];
        for (size_t j = 0; j < flds.size(); ++j) {
            outFile << "      \"" << escape(flds[j].first) << "\": " << flds[j].second;
            if (j + 1 < flds.size()) outFile << ',';
            outFile << '\n';
        }
        outFile << "    }";
        if (i + 1 < items.size()) outFile << ',';
        outFile << '\n';
    }
    outFile << "  ]\n";
    outFile << "}\n";
    return true;
}

} // namespace JsonWriter
