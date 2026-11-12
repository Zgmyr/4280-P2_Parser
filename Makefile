CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

TARGET = P1

$(TARGET): main.o scanner.o
	$(CXX) $(CXXFLAGS) $^ -o $@

%.o: %.cpp scanner.h token.h
	$(CXX) $(CXXFLAGS) -c $<

.PHONY: clean

clean:
	rm -f tmp_input.fs26s2 *.o $(TARGET)
