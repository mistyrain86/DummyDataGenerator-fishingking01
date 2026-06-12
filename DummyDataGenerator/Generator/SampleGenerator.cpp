#include "SampleGenerator.h"
#include <sstream>
#include <iomanip>
#include <ctime>

namespace {

const char* MATERIALS[]  = { "Si", "GaAs", "SiC", "GaN", "InP", "Ge" };
const char* CATEGORIES[] = { "DRAM", "NAND", "Logic", "Power", "RF", "LED", "CIS" };

constexpr int MAT_COUNT = 6;
constexpr int CAT_COUNT = 7;

} // namespace

SampleGenerator::SampleGenerator(unsigned int seed) : rng_(seed) {}

std::string SampleGenerator::makeName(int index) {
    std::uniform_int_distribution<int> matDist(0, MAT_COUNT - 1);
    std::uniform_int_distribution<int> catDist(0, CAT_COUNT - 1);
    std::ostringstream oss;
    oss << MATERIALS[matDist(rng_)]
        << '-'
        << CATEGORIES[catDist(rng_)]
        << '-'
        << std::setw(3) << std::setfill('0') << (index + 1);
    return oss.str();
}

std::string SampleGenerator::makeTimestamp(int daysAgo) {
    std::time_t now = std::time(nullptr);
    now -= static_cast<std::time_t>(daysAgo) * 86400;

    struct tm t = {};
#ifdef _WIN32
    localtime_s(&t, &now);
#else
    localtime_r(&now, &t);
#endif

    std::uniform_int_distribution<int> hDist(0, 23);
    std::uniform_int_distribution<int> mDist(0, 59);
    std::uniform_int_distribution<int> sDist(0, 59);
    t.tm_hour = hDist(rng_);
    t.tm_min  = mDist(rng_);
    t.tm_sec  = sDist(rng_);

    std::ostringstream oss;
    oss << (1900 + t.tm_year) << '-'
        << std::setw(2) << std::setfill('0') << (1 + t.tm_mon)  << '-'
        << std::setw(2) << std::setfill('0') << t.tm_mday        << 'T'
        << std::setw(2) << std::setfill('0') << t.tm_hour        << ':'
        << std::setw(2) << std::setfill('0') << t.tm_min         << ':'
        << std::setw(2) << std::setfill('0') << t.tm_sec;
    return oss.str();
}

std::vector<Sample> SampleGenerator::generate(int count) {
    std::vector<Sample> result;
    result.reserve(count);

    std::uniform_int_distribution<int>    quantityDist(50,  500);
    std::uniform_real_distribution<double> yieldDist  (0.72, 0.99);
    std::uniform_real_distribution<double> cycleDist  (1.5,  24.0);
    std::uniform_int_distribution<int>    daysDist   (1,   180);

    for (int i = 0; i < count; ++i) {
        Sample s;
        std::ostringstream idOss;
        idOss << "SAMP-" << std::setw(4) << std::setfill('0') << (i + 1);
        s.id           = idOss.str();
        s.name         = makeName(i);
        s.quantity     = quantityDist(rng_);
        s.yield        = yieldDist(rng_);
        s.cycleTime    = cycleDist(rng_);
        s.registeredAt = makeTimestamp(daysDist(rng_));
        result.push_back(std::move(s));
    }
    return result;
}
