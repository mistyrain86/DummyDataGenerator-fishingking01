#pragma once
#include <string>

class GeneratorView {
public:
    void run();

private:
    void renderHeader();
    void showMainMenu();
    void quickGenerate();
    void customGenerate();
    bool doGenerate(const std::string& outDir, int sampleCount, int orderCount, unsigned int seed);
    void printResult(const std::string& outDir, int sampleCount, int orderCount, bool success);

    static std::string promptLine(const std::string& msg);
    static int         promptInt (const std::string& msg, int defaultVal, int minVal, int maxVal);
};
