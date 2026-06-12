#include "GeneratorView.h"
#include "../Generator/SampleGenerator.h"
#include "../Generator/OrderGenerator.h"
#include "../Util/JsonWriter.h"
#include "../Model/OrderStatus.h"

#include <iostream>
#include <sstream>
#include <iomanip>
#include <filesystem>

#ifdef _WIN32
#include <windows.h>
#endif

namespace fs = std::filesystem;

// ── ANSI 색상 ─────────────────────────────────────────────────────────────────
namespace Color {
    const std::string RESET   = "\033[0m";
    const std::string BOLD    = "\033[1m";
    const std::string CYAN    = "\033[96m";
    const std::string GREEN   = "\033[92m";
    const std::string YELLOW  = "\033[93m";
    const std::string RED     = "\033[91m";
    const std::string BLUE    = "\033[94m";
    const std::string GRAY    = "\033[90m";
    const std::string WHITE   = "\033[97m";
}

// ── 헬퍼 ──────────────────────────────────────────────────────────────────────
static void enableAnsi() {
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD  mode = 0;
    if (GetConsoleMode(h, &mode))
        SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
}

static void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    std::cout << "\033[2J\033[H";
#endif
}

// ── GeneratorView 구현 ────────────────────────────────────────────────────────
void GeneratorView::renderHeader() {
    std::cout << Color::CYAN << Color::BOLD;
    std::cout << "╔══════════════════════════════════════════════════════╗\n";
    std::cout << "║      반도체 시료 관리 ─ Dummy Data Generator         ║\n";
    std::cout << "║      DataMonitor 테스트 데이터 자동 생성 도구        ║\n";
    std::cout << "╚══════════════════════════════════════════════════════╝\n";
    std::cout << Color::RESET;
}

void GeneratorView::run() {
    enableAnsi();
    clearScreen();
    renderHeader();
    std::cout << '\n';

    bool running = true;
    while (running) {
        showMainMenu();
        std::cout << Color::BOLD << "선택 > " << Color::RESET;
        std::string choice;
        std::getline(std::cin, choice);

        if      (choice == "1") quickGenerate();
        else if (choice == "2") customGenerate();
        else if (choice == "3" || choice == "q" || choice == "Q") running = false;
        else    std::cout << Color::YELLOW << "[!] 올바른 메뉴 번호를 입력해주세요.\n" << Color::RESET;

        std::cout << '\n';
    }
    std::cout << Color::GRAY << "종료합니다.\n" << Color::RESET;
}

void GeneratorView::showMainMenu() {
    std::cout << Color::BLUE
        << "┌──────────────────────────────────────────────┐\n"
        << "│                  메인 메뉴                   │\n"
        << "├──────────────────────────────────────────────┤\n"
        << "│  [1] 빠른 생성  (시료 5건 / 주문 20건)       │\n"
        << "│  [2] 사용자 정의 생성  (건수·경로 직접 설정) │\n"
        << "│  [3] 종료                                    │\n"
        << "└──────────────────────────────────────────────┘\n"
        << Color::RESET;
}

void GeneratorView::quickGenerate() {
    std::cout << Color::YELLOW << "\n[빠른 생성] 기본 설정으로 데이터를 생성합니다.\n" << Color::RESET;
    std::cout << Color::GRAY
        << "  출력 경로 : data/\n"
        << "  시료 수   : 5\n"
        << "  주문 수   : 20\n\n"
        << Color::RESET;
    std::cout << "계속하시겠습니까? (Y/n): ";
    std::string confirm;
    std::getline(std::cin, confirm);
    if (!confirm.empty() && (confirm[0] == 'n' || confirm[0] == 'N')) return;

    bool ok = doGenerate("data", 5, 20, 42u);
    printResult("data", 5, 20, ok);
}

void GeneratorView::customGenerate() {
    std::cout << Color::YELLOW << "\n[사용자 정의 생성]\n" << Color::RESET;

    std::cout << "출력 디렉토리 경로 (기본: data): ";
    std::string outDir;
    std::getline(std::cin, outDir);
    if (outDir.empty()) outDir = "data";

    int sampleCount = promptInt("시료(Sample) 수 (1~100, 기본: 5)  : ", 5,  1, 100);
    int orderCount  = promptInt("주문(Order)  수 (1~500, 기본: 20) : ", 20, 1, 500);

    std::cout << Color::GRAY
        << "\n  출력 경로 : " << outDir << "/\n"
        << "  시료 수   : " << sampleCount << "\n"
        << "  주문 수   : " << orderCount  << "\n\n"
        << Color::RESET;
    std::cout << "계속하시겠습니까? (Y/n): ";
    std::string confirm;
    std::getline(std::cin, confirm);
    if (!confirm.empty() && (confirm[0] == 'n' || confirm[0] == 'N')) return;

    bool ok = doGenerate(outDir, sampleCount, orderCount, 42u);
    printResult(outDir, sampleCount, orderCount, ok);
}

bool GeneratorView::doGenerate(
    const std::string& outDir,
    int sampleCount, int orderCount,
    unsigned int seed)
{
    // 출력 디렉토리 생성
    try {
        fs::create_directories(outDir);
    } catch (...) {
        std::cerr << Color::RED << "[오류] 디렉토리 생성 실패: " << outDir << Color::RESET << '\n';
        return false;
    }

    std::cout << '\n';

    // 1. 시료 생성
    std::cout << Color::CYAN << "[1/4] 시료 데이터 생성 중...  " << Color::RESET;
    SampleGenerator sampleGen(seed);
    auto samples = sampleGen.generate(sampleCount);
    std::cout << Color::GREEN << "완료 (" << samples.size() << "건)" << Color::RESET << '\n';

    // 2. 주문 생성
    std::cout << Color::CYAN << "[2/4] 주문 데이터 생성 중...  " << Color::RESET;
    OrderGenerator orderGen(seed + 1000u);
    auto orders = orderGen.generate(orderCount, samples);
    std::cout << Color::GREEN << "완료 (" << orders.size() << "건)" << Color::RESET << '\n';

    // 3. samples.json 저장
    std::cout << Color::CYAN << "[3/4] samples.json 저장 중... " << Color::RESET;
    {
        std::vector<JsonWriter::Fields> items;
        items.reserve(samples.size());
        for (const auto& s : samples) {
            JsonWriter::Fields flds;
            flds.push_back({ "id",           JsonWriter::str(s.id)           });
            flds.push_back({ "name",         JsonWriter::str(s.name)         });
            flds.push_back({ "quantity",     JsonWriter::num(s.quantity)     });
            flds.push_back({ "yield",        JsonWriter::num(s.yield, 4)     });
            flds.push_back({ "cycleTime",    JsonWriter::num(s.cycleTime, 2) });
            flds.push_back({ "registeredAt", JsonWriter::str(s.registeredAt) });
            items.push_back(std::move(flds));
        }
        std::string path = outDir + "/samples.json";
        if (!JsonWriter::writeArrayFile(path, "samples", items)) {
            std::cerr << Color::RED << "\n[오류] " << path << " 저장 실패" << Color::RESET << '\n';
            return false;
        }
    }
    std::cout << Color::GREEN << "완료" << Color::RESET << '\n';

    // 4. orders.json 저장
    std::cout << Color::CYAN << "[4/4] orders.json 저장 중...  " << Color::RESET;
    {
        std::vector<JsonWriter::Fields> items;
        items.reserve(orders.size());
        for (const auto& o : orders) {
            JsonWriter::Fields flds;
            flds.push_back({ "id",                 JsonWriter::str(o.id)                         });
            flds.push_back({ "sampleId",           JsonWriter::str(o.sampleId)                   });
            flds.push_back({ "customerName",       JsonWriter::str(o.customerName)               });
            flds.push_back({ "quantity",           JsonWriter::num(o.quantity)                   });
            flds.push_back({ "status",             JsonWriter::str(toString(o.status))           });
            flds.push_back({ "orderedAt",          JsonWriter::str(o.orderedAt)                  });
            flds.push_back({ "requiredProduction", JsonWriter::num(o.requiredProduction)         });
            items.push_back(std::move(flds));
        }
        std::string path = outDir + "/orders.json";
        if (!JsonWriter::writeArrayFile(path, "orders", items)) {
            std::cerr << Color::RED << "\n[오류] " << path << " 저장 실패" << Color::RESET << '\n';
            return false;
        }
    }
    std::cout << Color::GREEN << "완료" << Color::RESET << '\n';

    return true;
}

void GeneratorView::printResult(
    const std::string& outDir,
    int sampleCount, int orderCount,
    bool success)
{
    std::cout << '\n';
    if (success) {
        std::cout << Color::GREEN << Color::BOLD
            << "╔══════════════════════════════════════╗\n"
            << "║            생성 완료!                ║\n"
            << "╚══════════════════════════════════════╝\n"
            << Color::RESET;
        std::cout << Color::WHITE
            << "  " << outDir << "/samples.json  (" << sampleCount << "건)\n"
            << "  " << outDir << "/orders.json   (" << orderCount  << "건)\n"
            << Color::RESET;
        std::cout << Color::GRAY
            << "\n  DataMonitor 실행 시 경로를 지정하세요:\n"
            << "  DataMonitor.exe " << outDir << "\n"
            << Color::RESET;
    } else {
        std::cout << Color::RED << Color::BOLD
            << "[실패] 데이터 생성 중 오류가 발생했습니다.\n"
            << Color::RESET;
    }
}

std::string GeneratorView::promptLine(const std::string& msg) {
    std::cout << msg;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

int GeneratorView::promptInt(const std::string& msg, int defaultVal, int minVal, int maxVal) {
    while (true) {
        std::cout << msg;
        std::string s;
        std::getline(std::cin, s);
        if (s.empty()) return defaultVal;
        try {
            int v = std::stoi(s);
            if (v >= minVal && v <= maxVal) return v;
        } catch (...) {}
        std::cout << Color::YELLOW
            << "  " << minVal << " ~ " << maxVal << " 범위로 입력해주세요.\n"
            << Color::RESET;
    }
}
