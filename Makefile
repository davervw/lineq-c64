CL65 ?= cl65
VICE ?= /c/Users/Dave/Downloads/GTK3VICE-3.10-win64/bin/x64sc.exe
TARGET := lineq.prg
SOURCES := src/main.c src/frac.c src/gcf.c src/linefns.c src/plot_line_text.c
HEADERS := include/frac.h include/gcf.h include/linefns.h include/plot_console.h
OBJDIR := objs
OBJECTS := $(SOURCES:src/%.c=$(OBJDIR)/%.o)

.PHONY: all run objects
all: $(TARGET)

objects: $(OBJECTS)

$(TARGET): $(OBJECTS)
	$(CL65) -t c64 -O -o $@ $(OBJECTS)

$(OBJDIR)/%.o: src/%.c $(HEADERS) | $(OBJDIR)
	$(CL65) -c -DCC65_TARGET -t c64 -O -I include -o $@ $<

$(OBJDIR):
	mkdir -p "$(OBJDIR)"
