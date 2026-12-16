#include <algorithm>
#include <array>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

constexpr int ordinary = 30;
constexpr int minutes = 60;
constexpr int runs = 1000;
constexpr unsigned seed = 20261216;

enum class Request { ordinary, unwanted };

struct Counts {
    int accepted = 0;
    int passed = 0;
    int rejected = 0;
};

Counts countMinute(const std::vector<Request>& requests, int limit) {
    Counts result;
    for (int i = 0; i < static_cast<int>(requests.size()); ++i) {
        if (requests[i] == Request::ordinary) {
            if (i < limit) ++result.accepted;
            else ++result.rejected;
        } else if (i < limit) {
            ++result.passed;
        }
    }
    return result;
}

Counts simulate(int limit, int unwanted, std::mt19937& random) {
    Counts total;
    std::vector<Request> requests(ordinary + unwanted);
    for (int hour = 0; hour < runs; ++hour) {
        for (int minute = 0; minute < minutes; ++minute) {
            auto split = requests.begin() + ordinary;
            std::fill(requests.begin(), split, Request::ordinary);
            std::fill(split, requests.end(), Request::unwanted);
            std::shuffle(requests.begin(), requests.end(), random);
            const auto result = countMinute(requests, limit);
            total.accepted += result.accepted;
            total.passed += result.passed;
            total.rejected += result.rejected;
        }
    }
    return total;
}

int main() {
    using R = Request;
    // Blocks of ten requests in a fixed order for the manual check.
    std::vector<Request> control;
    for (const auto type : {R::ordinary, R::unwanted,
                            R::ordinary, R::ordinary}) {
        control.insert(control.end(), 10, type);
    }
    const auto check = countMinute(control, 20);
    std::cout << "Control: " << check.accepted << ' ' << check.passed
              << ' ' << check.rejected << '\n';
    if (check.accepted != 10 || check.passed != 10 || check.rejected != 20) {
        return 1;
    }

    std::ofstream csv("results.csv");
    if (!csv) {
        std::cerr << "Cannot open results.csv\n";
        return 2;
    }
    const char* header = "limit,unwanted,accepted,passed,rejected\n";
    csv << header << std::fixed << std::setprecision(3);
    std::cout << header << std::fixed << std::setprecision(3);
    std::mt19937 random(seed);
    for (const int unwanted : {0, 30, 60}) {
        for (const int limit : {20, 40, 60}) {
            const auto total = simulate(limit, unwanted, random);
            for (std::ostream* output : {&std::cout, static_cast<std::ostream*>(&csv)}) {
                *output << limit << ',' << unwanted << ','
                        << static_cast<double>(total.accepted) / runs << ','
                        << static_cast<double>(total.passed) / runs << ','
                        << static_cast<double>(total.rejected) / runs << '\n';
            }
        }
    }
    csv.close();
    if (!csv) {
        std::cerr << "Cannot write results.csv\n";
        return 2;
    }
    return 0;
}
