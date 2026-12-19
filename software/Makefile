CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O2

# Default rule: runs when you type 'make' or 'make crc32_sw.exe'
crc32_sw.exe: crc32_sw.cpp
	$(CXX) $(CXXFLAGS) crc32_sw.cpp -o crc32_sw.exe

# Cleanup rule: runs when you type 'make clean'
clean:
	rm -f *.exe

