#include <cstddef>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

#include "hash_map.h"

[[noreturn]] void Fail(const char* message) {
    std::cerr << "Fail:\n";
    std::cerr << message;
    std::cout << "I want to get WA\n";
    std::exit(0);
}

struct StrangeInt {
    int x;
    static int counter;
    StrangeInt() { ++counter; }
    StrangeInt(int value) : x(value) { ++counter; }
    StrangeInt(const StrangeInt& rs) : x(rs.x) { ++counter; }
    bool operator==(const StrangeInt& rs) const { return x == rs.x; }

    static void Init() { counter = 0; }

    ~StrangeInt() { --counter; }

    friend std::ostream& operator<<(std::ostream& out,
                                    const StrangeInt& value) {
        out << value.x;
        return out;
    }
};
int StrangeInt::counter;

namespace std {
template <>
struct hash<StrangeInt> {
    size_t operator()(const StrangeInt& value) const { return value.x; }
};
}  // namespace std

namespace InternalTests {

void ConstCheck() {
    constexpr int kMissingKey = 7;
    const HashMap<int, int> kMap{{1, 5}, {3, 4}, {2, 1}};
    std::cerr << "check constness\n";
    if (kMap.empty()) {
        Fail("incorrect empty method");
    }

    static_assert(std::is_same<HashMap<int, int>::const_iterator,
                               decltype(kMap.begin())>::value,
                  "'begin' returns not a const iterator");
    auto hash_f = kMap.hash_function();
    std::cerr << hash_f(0) << "\n";
    for (auto cur : kMap) {
        std::cerr << cur.first << " " << cur.second << "\n";
    }

    HashMap<int, int>::const_iterator it = kMap.find(3);
    if (it->second != 4) {
        Fail("not found 3, incorrect find or insert");
    }
    it = kMap.find(kMissingKey);
    if (it != kMap.end()) {
        Fail("found 7? incorrect find or insert");
    }

    static_assert(
        std::is_same<const int,
                     std::remove_reference<decltype(kMap.at(1))>::type>::value,
        "'At' returns non const");
    std::cerr << "ok!\n";
}

void ExceptionCheck() {
    constexpr int kNegativeKey = -7;
    constexpr int kNegativeValue = -13;
    constexpr int kMissingKey = 8;
    constexpr int kValueAtZero = 8;
    const HashMap<int, int> kMap{
        {2, 3}, {kNegativeKey, kNegativeValue}, {0, kValueAtZero}};
    std::cerr << "check exception...\n";
    try {
        auto cur = kMap.at(kMissingKey);
        std::cerr << cur << "\n";
    } catch (const std::out_of_range&) {
        std::cerr << "ok!\n";
        return;
    } catch (...) {
        Fail("'at' doesn't throw std::out_of_range");
    }
    Fail("'at' doesn't throw anything");
}

void CheckDestructor() {
    std::cerr << "check destructor... ";
    StrangeInt::Init();
    {
        HashMap<StrangeInt, int> map{{5, 4}, {3, 2}, {1, 0}};
        if (map.size() != 3) {
            Fail("wrong size");
        }
    }
    if (StrangeInt::counter != 0) {
        Fail("wrong destructor (or constructors)");
    }
    {
        HashMap<StrangeInt, int> map{{-3, 3}, {-2, 2}, {-1, 1}};
        HashMap<StrangeInt, int> s1(map);
        s1.insert(std::make_pair(0, 0));
        HashMap<StrangeInt, int> s2(s1);
        if (s1.find(0) == s1.end()) {
            Fail("wrong find");
        }
    }
    if (StrangeInt::counter != 0) {
        Fail("wrong destructor (or constructors)");
    }
    std::cerr << "ok!\n";
}

void ReferenceCheck() {
    constexpr int kInitialValue = 7;
    constexpr int kAssignedValue = 7;
    HashMap<int, int> map{{3, 4}, {3, 5}, {4, kInitialValue}, {-1, -3}};
    std::cerr << "check references... ";
    map[3] = kAssignedValue;
    if (map[3] != kAssignedValue || map[0] != 0) {
        Fail("incorrect [ ]");
    }
    auto it = map.find(4);
    if (it == map.end()) {
        Fail("not found 4, incorrect find or insert");
    }
    it->second = 3;
    auto cur = map.find(4);
    if (cur->second != 3) {
        Fail("can't modify through iterator");
    }
    std::cerr << "ok!\n";
}

std::size_t StupidHash(int /*unused*/) { return 0; }

struct Hasher {
    std::hash<std::string> hasher;
    std::size_t operator()(const std::string& value) const {
        return hasher(value);
    }
};

constexpr int kHashModulus = 17239;
inline constexpr auto kSimpleHash =
    [](unsigned long long value) -> std::size_t {
    return value % kHashModulus;
};

void HashCheck() {
    std::cerr << "check hash functions\n";
    HashMap<std::string, std::string, Hasher> map{
        {"aba", "caba"}, {"simple", "case"}, {"test", "test"}};
    for (auto cur : map) {
        std::cerr << cur.first << " " << cur.second << "\n";
    }
    HashMap<int, std::string, std::remove_cv_t<decltype(kSimpleHash)>>
        second_map(kSimpleHash);
    second_map.insert(std::make_pair(0, "a"));
    second_map.insert(std::make_pair(0, "b"));
    second_map[kHashModulus] = "check";
    auto second_hash_fn = second_map.hash_function();
    if (second_hash_fn(kHashModulus) != 0) {
        Fail("wrong hash function in class");
    }
    if (second_map[0] != "a" || second_map[kHashModulus] != "check") {
        Fail("incorrect insert or [ ]");
    }
    for (auto cur : second_map) {
        std::cerr << cur.first << " " << cur.second << "\n";
    }

    constexpr int kEntryCount = 1000;
    HashMap<int, int, std::function<std::size_t(int)>> stupid_map(StupidHash);
    auto stupid_hash_fn = stupid_map.hash_function();
    for (int i = 0; i < kEntryCount; ++i) {
        stupid_map[i] = i + 1;
        if (stupid_hash_fn(i) != 0) {
            Fail("wrong hash function in class");
        }
    }
    if (stupid_map.size() != kEntryCount) {
        Fail("Wrong size");
    }
    std::cerr << "ok!\n";
}

void CheckCopy() {
    std::cerr << "check copy correctness...\n";
    HashMap<int, int> first;
    HashMap<int, int> second(first);
    second.insert(std::make_pair(1, 1));
    HashMap<int, int> third(second.begin(), second.end());
    third[0] = 5;
    if (third.size() != 2) {
        Fail("Wrong size");
    }
    first = third;
    second = second = first;
    if (first.find(0)->second != 5) {
        Fail("wrong find");
    }
    if (second[0] != 5) {
        Fail("wrong [ ]");
    }
    std::cerr << "ok!\n";
}

void CheckIterators() {
    std::cerr << "check iterators...\n";
    {
        HashMap<int, int> first{{0, 0}};
        HashMap<int, int>::iterator just_iterator;
        HashMap<int, int>::iterator it = first.begin();
        static_assert(
            std::is_same<const int, std::remove_reference<
                                        decltype(it->first)>::type>::value,
            "Iterator's key type isn't const");
        if (it++ != first.begin()) {
            Fail("bad post ++");
        }
        if (!(it == first.end())) {
            Fail("bad post ++");
        }
        if (++first.begin() != first.end()) {
            Fail("bad pre ++");
        }
        first.erase(0);
        if (first.begin() != first.end()) {
            Fail("bad begin or end");
        }
        just_iterator = first.begin();
    }

    {
        const HashMap<int, int> kFirst{{1, 1}};
        HashMap<int, int>::const_iterator just_iterator;
        HashMap<int, int>::const_iterator it = kFirst.begin();
        if (it++ != kFirst.begin()) {
            Fail("bad post ++");
        }
        if (!(it == kFirst.end())) {
            Fail("bad post ++");
        }
        if (++kFirst.begin() != kFirst.end()) {
            Fail("bad pre ++");
        }
        just_iterator = it;
    }

    std::cerr << "ok!\n";
}

void RunAll() {
    ConstCheck();
    ExceptionCheck();
    ReferenceCheck();
    HashCheck();
    CheckDestructor();
    CheckCopy();
    CheckIterators();
}
}  // namespace InternalTests

int main() {
    InternalTests::RunAll();
    return 0;
}
