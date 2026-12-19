#include <iostream>
#include <vector>
#include <array>
#include <cstdint>
#include <chrono>
#include <iomanip>

// Bit-by-bit CRC32 (unoptimized software baseline)
uint32_t crc32_bitwise(const std::vector<uint8_t>& data) {
    uint32_t crc = 0xFFFFFFFF;
    for (uint8_t byte : data) {
        crc ^= byte;
        for (int i = 0; i < 8; ++i) {
            if (crc & 1) {
                crc = (crc >> 1) ^ 0xEDB88320;
            } else {
                crc >>= 1;
            }
        }
    }
    return ~crc;
}

// Helper: This computes the 256-entry lookup table
std::array<uint32_t, 256> generate_crc32_table() {
    std::array<uint32_t, 256> table{};
    for (uint32_t i = 0; i < 256; ++i) {
        uint32_t crc = i;
        for (int j = 0; j < 8; ++j) {
            if (crc & 1) {
                crc = (crc >> 1) ^ 0xEDB88320;
            } else {
                crc >>= 1;
            }
        }
        table[i] = crc;
    }
    return table;
}

// 2. Lookup-table CRC32 (optimized software version) that people came up with
uint32_t crc32_table_loop(const std::vector<uint8_t>& data, const std::array<uint32_t, 256>& table) {
    uint32_t crc = 0xFFFFFFFF;
    for (uint8_t byte : data) {
        uint8_t index = (crc ^ byte) & 0xFF;
        crc = (crc >> 8) ^ table[index];
    }
    return crc ^ 0xFFFFFFFF;
}

int main() {
    const size_t size = 10 * 1024 * 1024; // 10 MB dummy file
    std::vector<uint8_t> dummy_file(size, 0xAB);

    // Benchmark 1: Bitwise loop
    auto start1 = std::chrono::high_resolution_clock::now();
    uint32_t res1 = crc32_bitwise(dummy_file);
    auto end1 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> time1 = end1 - start1;

    // Benchmark 2: Lookup table loop (generate table once beforehand)
    auto table = generate_crc32_table();
    auto start2 = std::chrono::high_resolution_clock::now();
    uint32_t res2 = crc32_table_loop(dummy_file, table);
    auto end2 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> time2 = end2 - start2;

    std::cout << std::hex << std::uppercase;
    std::cout << "Bitwise CRC32:      0x" << res1 << std::dec << " (" << time1.count() << " ms)\n";
    std::cout << std::hex << std::uppercase;
    std::cout << "Lookup Table CRC32: 0x" << res2 << std::dec << " (" << time2.count() << " ms)\n";
    std::cout << "Software Speedup:   " << (time1.count() / time2.count()) << "x\n";

    return 0;
}
