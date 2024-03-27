# author: Radek Janečka
# email: xjanec34@stud.fit.vutbr.cz
# date: 27. 3. 2024

CC=g++
CFLAGS = -I$(IDIR) -std=c++2a -Wall -pedantic # -Wextra -Werror
MKDIR_Guard = @mkdir -p $(@D)

# basic directory structure
IDIR=include
SDIR=src
ODIR=obj

DEPS = $(wildcard $(IDIR)/*.h) $(wildcard $(IDIR)/*/*.h)
SRC = $(wildcard $(SDIR)/*.cpp) $(wildcard $(SDIR)/*/*.cpp)
OBJ = $(patsubst $(SDIR)/%.cpp, $(ODIR)/%.o, $(SRC))

all: ipk24chat-client

$(ODIR)/%.o: $(SDIR)/%.cpp $(DEPS)
	$(MKDIR_Guard)
	$(CC) -c -o $@ $< $(CFLAGS)

ipk24chat-client: $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS) $(LIBS)

.PHONY: clean

#TODO
#archive:
	#tar -cvf xjanec34.tar manual.pdf LICENSE Makefile README.md src/ include/

doxygen:
	doxygen Doxyfile

clean:
	rm -f $(ODIR)/*.o
	rm -f $(ODIR)/*/*.o
	rm -f ipk24chat-client