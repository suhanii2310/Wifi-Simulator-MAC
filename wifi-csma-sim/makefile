CXX = g++
# Added -fPIC which is required for shared libraries
CXXFLAGS = -std=c++11 -Wall -O2 -fPIC $(shell python3 -m pybind11 --includes)
# Specific flag for Mac to create a shared module
LDFLAGS = -shared -undefined dynamic_lookup

SRC_DIR = src
OBJ_DIR = obj

SOURCES = $(SRC_DIR)/main.cpp $(SRC_DIR)/models.cpp $(SRC_DIR)/simulator.cpp
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SOURCES))

# The name must match the module name in your C++ code
TARGET = sim$(shell python3-config --extension-suffix)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $(OBJECTS) -o $(TARGET)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) *.so