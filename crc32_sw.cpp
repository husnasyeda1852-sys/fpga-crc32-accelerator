#include <iostream>
#include <vector>
#include <cstdint>
#include <chrono>
#include <iomanip>

// Standard CRC32 software loop (the "slow" CPU baseline)
uint32_t crc32_software(const std::vector<uint8_t>& data) {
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

int main() {
    // Create a 10 MB dummy file in memory
    const size_t size = 10 * 1024 * 1024;
    std::vector<uint8_t> dummy_file(size, 0xAB);

    auto start = std::chrono::high_resolution_clock::now();
    uint32_t result = crc32_software(dummy_file);
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double, std::milli> elapsed = end - start;

    std::cout << "CRC32 Fingerprint: 0x" << std::hex << std::uppercase << result << "\n";
    std::cout << std::dec << "Software Time (10 MB): " << elapsed.count() << " ms\n";

    return 0;
}
