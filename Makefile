# compiler and flags
CXX = g++ -g
CXXFLAGS = -Wall -Werror -pedantic -Wshadow -std=c++14 $(shell wx-config --cxxflags)

BUILDDIR = build
SRCDIR = src

INCLUDE_DIR = -I/usr/include/wx-3.2
LDFLAGS = $(shell wx-config --libs) -lfmt

# The source and target files
SRC = $(wildcard $(SRCDIR)/*.cpp)
OBJ = $(SRC:$(SRCDIR)/%.cpp=$(BUILDDIR)/%.o)
EXEC = wxWindow

# Default target
all: $(EXEC)

# Linking the executable
$(EXEC): $(OBJ)
	$(CXX) $(OBJ) -o $(BUILDDIR)/$(EXEC) $(LDFLAGS)

# Compiling the object files
$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDE_DIR) -c $< -o $@

run: $(EXEC)
	./$(BUILDDIR)/$(EXEC)

# Clean up
clean:
	rm -f $(BUILDDIR)/*.o $(BUILDDIR)/$(EXEC)

run_docker:
	docker run --rm -it -p 5000:80 -p 25:25 -p143:143 -p 110:110 --hostname=localhost rnwood/smtp4dev
