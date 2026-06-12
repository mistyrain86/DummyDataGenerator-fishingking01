#include "OrderGenerator.h"
#include <sstream>
#include <iomanip>
#include <ctime>

namespace {

const char* CUSTOMERS[] = {
    "삼성전자",          "SK하이닉스",     "에스케이실트론",
    "LG이노텍",          "현대전자",        "DB하이텍",
    "Micron Technology", "Intel Corp",      "TSMC",
    "Qualcomm",          "NVIDIA",          "Applied Materials"
};
constexpr int CUSTOMER_COUNT = 12;

// RESERVED 30 / CONFIRMED 25 / PRODUCING 20 / RELEASE 15 / REJECTED 10
const OrderStatus STATUS_TABLE[] = {
    OrderStatus::RESERVED,  OrderStatus::RESERVED,  OrderStatus::RESERVED,
    OrderStatus::CONFIRMED, OrderStatus::CONFIRMED,
    OrderStatus::PRODUCING, OrderStatus::PRODUCING,
    OrderStatus::RELEASE,
    OrderStatus::REJECTED
};
constexpr int STATUS_TABLE_SIZE = 9;

} // namespace

OrderGenerator::OrderGenerator(unsigned int seed) : rng_(seed) {}

std::string OrderGenerator::makeTimestamp(int daysAgo) {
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
        << std::setw(2) << std::setfill('0') << (1 + t.tm_mon) << '-'
        << std::setw(2) << std::setfill('0') << t.tm_mday       << 'T'
        << std::setw(2) << std::setfill('0') << t.tm_hour       << ':'
        << std::setw(2) << std::setfill('0') << t.tm_min        << ':'
        << std::setw(2) << std::setfill('0') << t.tm_sec;
    return oss.str();
}

std::vector<Order> OrderGenerator::generate(int count, const std::vector<Sample>& samples) {
    if (samples.empty()) return {};

    std::vector<Order> result;
    result.reserve(count);

    std::uniform_int_distribution<int> custDist  (0, CUSTOMER_COUNT - 1);
    std::uniform_int_distribution<int> sampDist  (0, static_cast<int>(samples.size()) - 1);
    std::uniform_int_distribution<int> qtyDist   (10, 200);
    std::uniform_int_distribution<int> daysDist  (1,  120);
    std::uniform_int_distribution<int> bufferDist(5,   30);
    std::uniform_int_distribution<int> statDist  (0, STATUS_TABLE_SIZE - 1);

    for (int i = 0; i < count; ++i) {
        Order o;
        std::ostringstream idOss;
        idOss << "ORD-" << std::setw(5) << std::setfill('0') << (i + 1);
        o.id                 = idOss.str();
        o.sampleId           = samples[sampDist(rng_)].id;
        o.customerName       = CUSTOMERS[custDist(rng_)];
        o.quantity           = qtyDist(rng_);
        o.status             = STATUS_TABLE[statDist(rng_)];
        o.orderedAt          = makeTimestamp(daysDist(rng_));
        o.requiredProduction = o.quantity + bufferDist(rng_);
        result.push_back(std::move(o));
    }
    return result;
}
