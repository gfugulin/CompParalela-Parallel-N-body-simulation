COMPILER=gcc

# Flags
CFLAGS=-O3 -Wall -std=gnu11 -lm
OMP_FLAGS=-fopenmp

# Files to compile
OBJECTS=nbody.c
PARALLEL_OBJECTS=nbody_parallel.c

# Executable names
EXE=nbody
PARALLEL_EXE=nbody_parallel

all: $(EXE) $(PARALLEL_EXE)

$(EXE): $(OBJECTS)
	$(COMPILER) $(OBJECTS) $(CFLAGS) $(OMP_FLAGS) -o $(EXE)

$(PARALLEL_EXE): $(PARALLEL_OBJECTS)
	$(COMPILER) $(PARALLEL_OBJECTS) $(CFLAGS) $(OMP_FLAGS) -o $(PARALLEL_EXE)

run:
	./$(EXE)

run_parallel:
	./$(PARALLEL_EXE)

clean:
	rm -f $(EXE) $(PARALLEL_EXE)

