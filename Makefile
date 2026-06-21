CXX = g++

# -I tells the compiler exactly where to look for the SFML .h files
CXXFLAGS = -Wall -std=c++17 -I./include -I"C:/msys64/ucrt64/include"

# -L tells the linker exactly where to look for the SFML machine code
# MAGIC FLAGS ADDED HERE: -static-libgcc and -static-libstdc++
LDFLAGS = -L"C:/msys64/ucrt64/lib" -lsfml-graphics -lsfml-window -lsfml-system -static-libgcc -static-libstdc++
SRC_DIR = src
BIN_DIR = bin
TARGET = $(BIN_DIR)/engine
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)

all: $(TARGET)

$(TARGET): $(SOURCES)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LDFLAGS)
	@echo "Build successful! Executable created in $(BIN_DIR)"

clean:
	rm -rf $(BIN_DIR)/*