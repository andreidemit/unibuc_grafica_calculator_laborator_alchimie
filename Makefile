# Makefile pentru Laboratorul Alchimistului
# macOS cu GLUT (framework nativ)

CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -Wno-deprecated-declarations
LDFLAGS = -framework OpenGL -framework GLUT

# Directoare
SRCDIR = src
OBJDIR = obj

# Fisiere sursa
SRCS = main.cpp globals.cpp obiect.cpp render.cpp input.cpp
OBJS = $(patsubst %.cpp,$(OBJDIR)/%.o,$(SRCS))

# Numele executabilului
TARGET = alchemist_lab

# Regula implicita
all: $(OBJDIR) $(TARGET)

# Creare director pentru obiecte daca nu exista
$(OBJDIR):
	mkdir -p $(OBJDIR)

# Linkare
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Compilare fisiere .cpp in .o
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Dependente header
$(OBJDIR)/main.o: $(SRCDIR)/main.cpp $(SRCDIR)/config.h $(SRCDIR)/globals.h $(SRCDIR)/render.h $(SRCDIR)/input.h $(SRCDIR)/obiect.h
$(OBJDIR)/globals.o: $(SRCDIR)/globals.cpp $(SRCDIR)/globals.h $(SRCDIR)/config.h
$(OBJDIR)/obiect.o: $(SRCDIR)/obiect.cpp $(SRCDIR)/obiect.h $(SRCDIR)/config.h $(SRCDIR)/globals.h
$(OBJDIR)/render.o: $(SRCDIR)/render.cpp $(SRCDIR)/render.h $(SRCDIR)/config.h $(SRCDIR)/globals.h $(SRCDIR)/obiect.h
$(OBJDIR)/input.o: $(SRCDIR)/input.cpp $(SRCDIR)/input.h $(SRCDIR)/config.h $(SRCDIR)/globals.h

# Curatare
clean:
	rm -rf $(OBJDIR) $(TARGET)

# Rulare
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
