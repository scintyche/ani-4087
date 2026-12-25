#include <algorithm>
#include <iostream>
#include <string>

struct TypeInfo {
    long long size;
    long long align;
};

static TypeInfo getTypeInfo(const std::string& name) {
    if (name == "U8" || name == "BOOL") return {1, 1};
    if (name == "U16") return {2, 2};
    if (name == "U32" || name == "F32") return {4, 4};
    if (name == "F64") return {8, 8};
    if (name == "VEC3") return {12, 4};
    if (name == "QUAT") return {16, 4};
    if (name == "POSE") return {28, 4};
    return {0, 1};
}

static long long alignUp(long long value, long long align) {
    if (align <= 1) return value;
    long long rem = value % align;
    if (rem == 0) return value;
    return value + (align - rem);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long k = 0;
    if (!(std::cin >> k)) {
        return 0;
    }

    long long brut = 0;
    long long offset = 0;
    long long maxAlign = 1;

    for (long long i = 1; i <= k; ++i) {
        std::string typeName;
        std::cin >> typeName;
        TypeInfo info = getTypeInfo(typeName);

        offset = alignUp(offset, info.align);
        std::cout << i << ' ' << typeName << ' ' << offset << '\n';

        offset += info.size;
        brut += info.size;
        maxAlign = std::max(maxAlign, info.align);
    }

    long long structSize = (k == 0) ? 0 : alignUp(offset, maxAlign);
    long long datagramSize = structSize + 28;

    std::cout << "BRUT " << brut << '\n';
    std::cout << "STRUCTURE " << structSize << '\n';
    std::cout << "DATAGRAMME " << datagramSize << '\n';

    long long l = 0;
    if (!(std::cin >> l)) {
        return 0;
    }

    for (long long i = 0; i < l; ++i) {
        long long p = 0;
        long long h = 0;
        std::cin >> p >> h;

        long long octets = structSize * p * h;
        long long dixiemes = (octets * 10 + 512) / 1024;
        long long entiere = dixiemes / 10;
        long long decimale = dixiemes % 10;

        std::cout << p << ' ' << h << ' ' << octets << ' '
                  << entiere << '.' << decimale << '\n';
    }

    return 0;
}

