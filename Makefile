CXX      = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iheaders -Itests
BUILD    = build

SRC_TOUS    = $(wildcard sources/*.cpp)
SRC_COMMUNS = $(filter-out sources/main.cpp, $(SRC_TOUS))
SRC_TESTS   = $(wildcard tests/*.cpp)
HEADERS     = $(wildcard headers/*.h)

OBJ_COMMUNS = $(patsubst %.cpp, $(BUILD)/%.o, $(SRC_COMMUNS))
OBJ_APP     = $(BUILD)/sources/main.o
OBJ_TESTS   = $(patsubst %.cpp, $(BUILD)/%.o, $(SRC_TESTS))

APP   = $(BUILD)/maquette
TESTS = $(BUILD)/testsMaquette

all: $(APP)

$(APP): $(OBJ_COMMUNS) $(OBJ_APP)
	$(CXX) $^ -o $@

$(TESTS): $(OBJ_COMMUNS) $(OBJ_TESTS)
	$(CXX) $^ -o $@

$(BUILD)/%.o: %.cpp $(HEADERS)
	mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(APP)
	./$(APP)

test: $(TESTS)
	./$(TESTS)

clean:
	rm -rf $(BUILD)

.PHONY: all run test clean